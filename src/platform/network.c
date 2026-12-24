/* Games against other players: DirectPlay and the serial port library of the original are not there yet, so every
 * attempt to connect fails the way it did on a computer without them. docs/ROADMAP.md says what is to replace them.
 */
#include <string.h>
#include <windows.h>

HRESULT WINAPI DirectPlayCreate(void *provider, void **result, void *outer)
{
    (void)provider;
    (void)outer;
    *result = NULL;
    return E_NOTIMPL;
}

/* The game calls it by this name; no kind of connection is found. */
HRESULT WINAPI DirectPlayEnumerateA_0053a048(void *found, void *parameter)
{
    (void)found;
    (void)parameter;
    return S_OK;
}

int __fastcall read_serial_buffer(void *port, void *buffer, int count, int milliseconds)
{
    (void)port;
    (void)buffer;
    (void)count;
    (void)milliseconds;
    return 0;
}

int __fastcall write_serial_buffer(void *port, void *buffer, int count, int milliseconds)
{
    (void)port;
    (void)buffer;
    (void)count;
    (void)milliseconds;
    return 0;
}

int send_by_zmodem(void *port, const char *name, void *message, void *progress, int unused)
{
    (void)port;
    (void)name;
    (void)message;
    (void)progress;
    (void)unused;
    return -1;
}

int receive_by_zmodem(void *port, void *message, void *progress, int unused)
{
    (void)port;
    (void)message;
    (void)progress;
    (void)unused;
    return -1;
}

void __fastcall set_transfer_idle_call(void *call)
{
    (void)call;
}
