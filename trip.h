#ifndef LIBTRIP_H
#define LIBTRIP_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TRIP_SECTOR_BYTES 2048

//Buncha return codes :p
#define trip_OK 0
#define trip_BUSY 1 // If you get trip_poll(), job is still running
#define trip_E_NO_SH1 -1 // No answer from firmware
#define trip_E_TIMEOUT -2 // CD block didnt answer 
#define trip_E_REJECTED -3 // CD block refused the command (Get used to seeing this lmao)
#define trip_E_FAILED -4 // Job failed & ended (maybe check the results high byte)
#define trip_E_ARGUMENT -5 // This means a bad argument (partition, size, or some other shit)
#define trip_E_NO_SPACE -6 // no free buffer sectors

typedef enum {
        trip_NONE = 0, // trip_init() wasnt called
        trip_SH1, // jobs run on the SH-1
        trip_SH2  // run modules with an SH2 ver on the cpu doig the calling
} trip_backend_t;


// I'm still working on getting my own version of this to work, SO THE CODE BELOW THIS IS MOSTLY CLAUDESLOP!! U have been warned.



/* The transport: how the library reaches the CD-Block's registers. trip_saturn_port() is the
 * real hardware. Tests swap in one that drives an emulator. Byte buffers are passed as is: on the
 * Saturn, memory order is the CD-Block's order (big-endian). */
typedef struct trip_port {
        void (*write_cr)(void *ctx, const uint16_t cr[4]);   /* CR1..CR4, CR4 last */
        void (*read_cr)(void *ctx, uint16_t cr[4]);
        uint16_t (*read_hirq)(void *ctx);
        void (*write_hirq)(void *ctx, uint16_t value);       /* 0 bits clear flags, 1 bits keep */
        void (*write_data)(void *ctx, const uint8_t *bytes, uint32_t count); /* count even */
        void (*read_data)(void *ctx, uint8_t *bytes, uint32_t count);
        void (*idle)(void *ctx);                              /* called while waiting */
        void *ctx;
        uint32_t wait_polls;                                  /* polls before trip_E_TIMEOUT */
} trip_port_t;

/* The Saturn's own CD-Block registers (0x25890000) and data port (0x25818000). */
const trip_port_t *trip_saturn_port(void);

typedef struct {
        trip_backend_t backend;
        uint8_t protocol;       /* the resident firmware's protocol version (AD) */
        uint16_t activations;   /* times the firmware was turned on since it was installed */
} trip_info_t;

/* Finds the resident firmware: AD, and if it does not answer, 93 to turn it on and AD again.
 * Returns trip_OK with info->backend trip_SH1, or trip_OK with trip_SH2 when there is none. */
int trip_init(const trip_port_t *port, trip_info_t *info);
trip_backend_t trip_backend(void);

/* A module: its package (image plus CRC, see tools/package.py) and, once loaded, its handle. Only
 * one module fits on the SH-1 at a time; loading another replaces it, and trip_module_load()
 * skips the upload when the module is already the loaded one. */
typedef struct {
        const void *package;    /* 4-byte aligned */
        uint32_t bytes;
        uint8_t handle;         /* set by trip_module_load(), 0 = not loaded */
} trip_module_t;

/* Uploads and loads a module through partition `scratch` (left empty afterwards). */
int trip_module_load(trip_module_t *module, uint8_t scratch);

/* 64: puts bytes (rounded up to whole sectors, the last padded with what follows in memory) through
 * filter `partition`. data 4-byte aligned. */
int trip_put(uint8_t partition, const void *data, uint32_t bytes);

/* 61: gets `sectors` sectors from `position` of `partition` into data (4-byte aligned). */
int trip_get(uint8_t partition, uint16_t position, uint16_t sectors, void *data);

/* 62: deletes every sector of `partition`. */
int trip_delete(uint8_t partition);

/* 51: how many sectors `partition` holds, or a negative error. */
int trip_sectors(uint8_t partition);

/* AB: starts a job of the module with a 32-bit argument (its meaning is the module's). One job at
 * a time. Returns at once. */
int trip_submit(const trip_module_t *module, uint32_t argument);

/* Checks the job without waiting: trip_BUSY, trip_OK (done, *result set) or trip_E_FAILED
 * (*result = reason << 24 | detail). */
int trip_poll(uint32_t *result);

/* Waits for the job: trip_poll() until it is not busy. */
int trip_wait(uint32_t *result);

/* Low level: sends a command and reads the answer. wait_flags (HIRQ bits) are waited for too. */
int trip_command(const uint16_t cr[4], uint16_t wait_flags, uint16_t answer[4]);

#ifdef __cplusplus
}
#endif

#endif
