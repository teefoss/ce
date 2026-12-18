#include "ce_output_queue.h"

#include <stdlib.h>
#include <string.h>

#define INITIAL_TEXT_CAPACITY 1024

static void _lock(CeOutputQueue_t* queue){
#if defined(PLATFORM_WINDOWS)
     EnterCriticalSection(&queue->lock);
#else
     pthread_mutex_lock(&queue->lock);
#endif
}

static void _unlock(CeOutputQueue_t* queue){
#if defined(PLATFORM_WINDOWS)
     LeaveCriticalSection(&queue->lock);
#else
     pthread_mutex_unlock(&queue->lock);
#endif
}

// make room for count more bytes of text plus a terminator, call with the lock held
static bool _reserve_locked(CeOutputQueue_t* queue, int64_t count){
     int64_t needed = queue->text_len + count + 1;
     if(needed <= queue->text_capacity) return true;

     int64_t new_capacity = queue->text_capacity ? queue->text_capacity : INITIAL_TEXT_CAPACITY;
     while(new_capacity < needed) new_capacity *= 2;

     char* new_text = realloc(queue->text, new_capacity);
     if(!new_text) return false;
     queue->text = new_text;
     queue->text_capacity = new_capacity;
     return true;
}

// sanitize bytes onto the end of the text, after any partial character left by the last push,
// call with the lock held
static void _append_locked(CeOutputQueue_t* queue, const unsigned char* bytes, int64_t len, bool at_end){
     const unsigned char* in = bytes;
     int64_t in_len = len;
     unsigned char* joined = NULL;
     if(queue->partial_len > 0){
          joined = malloc(queue->partial_len + len);
          if(!joined) return;
          memcpy(joined, queue->partial, queue->partial_len);
          if(len > 0) memcpy(joined + queue->partial_len, bytes, len);
          in = joined;
          in_len = queue->partial_len + len;
     }

     if(in_len == 0 || !_reserve_locked(queue, in_len * 2)){
          free(joined);
          return;
     }

     int64_t out_len = 0;
     int64_t used_len = ce_output_sanitize(in, in_len, at_end, queue->text + queue->text_len, &out_len);
     queue->text_len += out_len;

     // ce_output_sanitize() only leaves the start of a utf8 character unused, at most 3 bytes
     queue->partial_len = in_len - used_len;
     if(queue->partial_len > (int64_t)(sizeof(queue->partial))) queue->partial_len = sizeof(queue->partial);
     memcpy(queue->partial, in + used_len, queue->partial_len);
     free(joined);
}

bool ce_output_queue_init(CeOutputQueue_t* queue){
     memset(queue, 0, sizeof(*queue));
#if defined(PLATFORM_WINDOWS)
     InitializeCriticalSection(&queue->lock);
#else
     if(pthread_mutex_init(&queue->lock, NULL) != 0) return false;
#endif
     queue->initialized = true;
     return true;
}

void ce_output_queue_free(CeOutputQueue_t* queue){
     if(!queue->initialized) return;
     free(queue->text);
#if defined(PLATFORM_WINDOWS)
     DeleteCriticalSection(&queue->lock);
#else
     pthread_mutex_destroy(&queue->lock);
#endif
     memset(queue, 0, sizeof(*queue));
}

void ce_output_queue_reset(CeOutputQueue_t* queue){
     if(!queue->initialized) return;
     _lock(queue);
     free(queue->text);
     queue->text = NULL;
     queue->text_len = 0;
     queue->text_capacity = 0;
     queue->partial_len = 0;
     queue->finished = false;
     queue->cancelled = false;
     _unlock(queue);
}

void ce_output_queue_push_output(CeOutputQueue_t* queue, const char* bytes, int64_t len){
     if(!queue->initialized) return;
     _lock(queue);
     _append_locked(queue, (const unsigned char*)(bytes), len, false);
     _unlock(queue);
}

void ce_output_queue_push_message(CeOutputQueue_t* queue, const char* message){
     if(!queue->initialized) return;
     _lock(queue);
     _append_locked(queue, (const unsigned char*)(message), strlen(message), true);
     _unlock(queue);
}

void ce_output_queue_finish(CeOutputQueue_t* queue){
     if(!queue->initialized) return;
     _lock(queue);
     _append_locked(queue, NULL, 0, true);
     queue->finished = true;
     _unlock(queue);
}

bool ce_output_queue_cancelled(CeOutputQueue_t* queue){
     if(!queue->initialized) return false;
     _lock(queue);
     bool cancelled = queue->cancelled;
     _unlock(queue);
     return cancelled;
}

void ce_output_queue_cancel(CeOutputQueue_t* queue){
     if(!queue->initialized) return;
     _lock(queue);
     queue->cancelled = true;
     _unlock(queue);
}

char* ce_output_queue_take(CeOutputQueue_t* queue, bool* finished){
     if(finished) *finished = false;
     if(!queue->initialized) return NULL;

     _lock(queue);
     char* text = NULL;
     if(queue->text_len > 0){
          text = queue->text;
          text[queue->text_len] = 0;
          queue->text = NULL;
          queue->text_len = 0;
          queue->text_capacity = 0;
     }
     if(finished) *finished = queue->finished;
     _unlock(queue);
     return text;
}

bool ce_output_queue_is_finished(CeOutputQueue_t* queue){
     if(!queue->initialized) return false;
     _lock(queue);
     bool finished = queue->finished;
     _unlock(queue);
     return finished;
}

int64_t ce_output_sanitize(const unsigned char* in, int64_t in_len, bool at_end, char* out, int64_t* out_len){
     int64_t i = 0;
     int64_t o = 0;
     while(i < in_len){
          unsigned char c = in[i];
          if(c < 0x80){
               out[o++] = (c < 32 && c != '\n') ? '?' : (char)(c);
               i++;
               continue;
          }

          // how long a utf8 sequence does this lead byte start, and what range must its second byte
          // be in to rule out overlong encodings, utf16 surrogates and code points past U+10FFFF
          int64_t sequence_len = 0;
          unsigned char second_min = 0x80;
          unsigned char second_max = 0xBF;
          if(c >= 0xC2 && c <= 0xDF){
               sequence_len = 2;
          }else if(c >= 0xE0 && c <= 0xEF){
               sequence_len = 3;
               if(c == 0xE0) second_min = 0xA0;
               if(c == 0xED) second_max = 0x9F;
          }else if(c >= 0xF0 && c <= 0xF4){
               sequence_len = 4;
               if(c == 0xF0) second_min = 0x90;
               if(c == 0xF4) second_max = 0x8F;
          }

          // count how many bytes of the sequence are present and valid
          int64_t valid_len = 0;
          if(sequence_len){
               valid_len = 1;
               while(valid_len < sequence_len && i + valid_len < in_len){
                    unsigned char b = in[i + valid_len];
                    unsigned char min = (valid_len == 1) ? second_min : 0x80;
                    unsigned char max = (valid_len == 1) ? second_max : 0xBF;
                    if(b < min || b > max) break;
                    valid_len++;
               }
          }

          if(sequence_len && valid_len == sequence_len){
               memcpy(out + o, in + i, sequence_len);
               o += sequence_len;
               i += sequence_len;
          }else if(sequence_len && i + valid_len == in_len && !at_end){
               break; // the rest of this character hasn't arrived yet
          }else if(c >= 0xA0){
               // latin-1 0xA0-0xFF is U+00A0-U+00FF, which is 2 bytes of utf8
               out[o++] = (char)(0xC0 | (c >> 6));
               out[o++] = (char)(0x80 | (c & 0x3F));
               i++;
          }else{
               out[o++] = '?';
               i++;
          }
     }

     out[o] = 0;
     *out_len = o;
     return i;
}
