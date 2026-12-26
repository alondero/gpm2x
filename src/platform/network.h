/* The two functions of Windows DirectPlay that the game calls by name; network.c says what they give. */
#ifndef GPM2X_NETWORK_H
#define GPM2X_NETWORK_H

#include <windows.h>

HRESULT WINAPI DirectPlayCreate(void *provider, void **result, void *outer);
HRESULT WINAPI DirectPlayEnumerateA_0053a048(void *call, void *context);

#endif
