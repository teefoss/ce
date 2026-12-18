#pragma once

#include <stdbool.h>
#include <stdint.h>

#if defined(PLATFORM_WINDOWS)
    #include <windows.h>
#else
    #include <pthread.h>
#endif

// Text that a background thread produces and the main thread consumes.
//
// Background threads must never touch buffers, because the main thread reads, edits and draws
// them without locking. Instead, a thread pushes its output here, and the main thread takes it
// and inserts it into a buffer.
//
// Pushed bytes are turned into valid utf8, because buffers assert on anything else. See
// ce_output_sanitize().
typedef struct{
#if defined(PLATFORM_WINDOWS)
     CRITICAL_SECTION lock;
#else
     pthread_mutex_t lock;
#endif
     bool initialized;

     // valid utf8 waiting for the main thread
     char* text;
     int64_t text_len;
     int64_t text_capacity;

     // the start of a utf8 character whose remaining bytes haven't been pushed yet
     unsigned char partial[4];
     int64_t partial_len;

     bool finished;  // the producer has pushed everything it is going to
     bool cancelled; // the consumer has asked the producer to stop
}CeOutputQueue_t;

bool ce_output_queue_init(CeOutputQueue_t* queue);
void ce_output_queue_free(CeOutputQueue_t* queue);

// Empty the queue and clear its flags so a new producer can use it. Only call this while no
// producer is running.
void ce_output_queue_reset(CeOutputQueue_t* queue);

// Producer side.
// Push program output. It may end partway through a utf8 character: the rest is expected in the
// next push.
void ce_output_queue_push_output(CeOutputQueue_t* queue, const char* bytes, int64_t len);
// Push a complete message, ending any partial character from earlier output first.
void ce_output_queue_push_message(CeOutputQueue_t* queue, const char* message);
// Mark the output complete, ending any partial character.
void ce_output_queue_finish(CeOutputQueue_t* queue);
// Whether the consumer has asked the producer to stop.
bool ce_output_queue_cancelled(CeOutputQueue_t* queue);

// Consumer side.
// Ask the producer to stop.
void ce_output_queue_cancel(CeOutputQueue_t* queue);
// Take the text waiting in the queue, or NULL if there is none. The caller frees it. If finished
// is not NULL, it is set when the producer has finished and nothing is left to take.
char* ce_output_queue_take(CeOutputQueue_t* queue, bool* finished);
bool ce_output_queue_is_finished(CeOutputQueue_t* queue);

// Turn program output into valid utf8 for a buffer. Valid utf8 is kept, and control characters
// other than newline become '?'. A byte that isn't part of valid utf8 is read as latin-1 ("extended
// ascii") if it is a printable latin-1 character (0xA0-0xFF), and otherwise becomes '?'. An
// incomplete utf8 character at the end of the input is left unused, so a later call can complete
// it, unless at_end is set. out needs room for (in_len * 2) + 1 bytes, since a latin-1 byte takes
// 2 bytes as utf8. Returns how many bytes of in were used.
int64_t ce_output_sanitize(const unsigned char* in, int64_t in_len, bool at_end, char* out, int64_t* out_len);
