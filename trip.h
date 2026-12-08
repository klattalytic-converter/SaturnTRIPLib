#include "trip.h"

#define CMOK 0x0001
#define DRDY 0x0002
#define EHST 0x0080
#define MPED 0x0800

#define STATUS_REJECT 0xFF
#define STATUS_WAIT 0x80

#define OP_LOAD 1
#define JOB_DONE 3
#define JOB_FAILED 4
#define JOB_ID 1

static const trip_port_t *port;
static trip_backend_t backend = trip_NONE;
static uint8_t loaded_handle;
static const void *loaded_package;
static int job_open;

trip_backend_t trip_backend(void)
{
        return backend;
}

static int wait_flags(uint16_t flags)
{
        uint32_t n;
        for (n = 0; n < port->wait_polls; n++) {
                if (port->read_hirq(port->ctx) & flags)
                        return trip_OK;
                if (port->idle)
                        port->idle(port->ctx);
        }
        return trip_E_TIMEOUT;
}

int trip_command(const uint16_t cr[4], uint16_t wait, uint16_t answer[4])
{
        uint16_t a[4];
        int r;

        if (!port)
                return trip_E_NO_SH1;
        // Clears CMOK flags we were waiting for, this is rough but who cares
        port->write_hirq(port->ctx, (uint16_t)~(CMOK | wait));
        port->write_cr(port->ctx, cr);
        r = wait_flags(CMOK);
        if (r)
                return r;
