// Native USB (USB-Serial-JTAG) host link: framed output, text-line input.
#ifndef MP_LINK_H
#define MP_LINK_H

#include <stddef.h>
#include <stdint.h>

namespace hostlink {

void begin();
// Sends one frame. Waits at most 2 ms for buffer space; on timeout the
// frame is dropped and counted, so a stalled host never stalls the scanner.
bool send(uint8_t type, const void* payload, uint16_t len, int waitMs = 2);
// printf as 'T' frames.
void say(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
// Non-blocking: returns a complete command line (without the newline), or
// nullptr.
const char* pollLine();
uint32_t drops();
// Optional binary endpoint checked before console lines, including partial or
// overflowed lines. A handler claiming USB must call setBinaryMode(true),
// which discards output still queued for the host.
void setByteHandler(bool (*handler)(uint8_t));
void setBinaryMode(bool enabled);
bool sendRaw(const uint8_t* data, size_t size);
// Queues one command line for the next pollLine(): one that arrived while the
// byte handler had USB, and that ended its session.
void pushLine(const char* line);

// Second host on the link UART (a XIAO ESP32-S3 Bluetooth bridge). Lines the
// bridge sends with a '~' prefix are handed in by nodelink; each one (an empty
// "~" is a keepalive) keeps the UART host alive for kUartHostMs. While it is,
// every frame is also written to the UART through the mirror writer, which
// must not block and returns false when it has no room (the frame is dropped).
constexpr int kUartHostMs = 3000;
void setMirror(bool (*writer)(const uint8_t*, size_t));
void uartLine(const char* text, size_t len);
bool uartHostActive();

}  // namespace hostlink

#endif
