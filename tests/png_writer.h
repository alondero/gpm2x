#ifndef GPM2X_TEST_PNG_WRITER_H
#define GPM2X_TEST_PNG_WRITER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long png_crc32(const unsigned char *data, size_t length)
{
    unsigned long crc = 0xffffffffUL;
    size_t i;
    int bit;

    for (i = 0; i < length; i++) {
        crc ^= data[i];
        for (bit = 0; bit < 8; bit++) {
            crc = (crc >> 1) ^ (0xedb88320UL & (0UL - (crc & 1UL)));
        }
    }
    return crc ^ 0xffffffffUL;
}

static unsigned long png_adler32(const unsigned char *data, size_t length)
{
    unsigned long a = 1, b = 0;
    size_t i;

    for (i = 0; i < length; i++) {
        a = (a + data[i]) % 65521UL;
        b = (b + a) % 65521UL;
    }
    return (b << 16) | a;
}

static void png_put32(unsigned char *at, unsigned long value)
{
    at[0] = (unsigned char)(value >> 24);
    at[1] = (unsigned char)(value >> 16);
    at[2] = (unsigned char)(value >> 8);
    at[3] = (unsigned char)value;
}

static void png_chunk(FILE *file, const char *kind, const unsigned char *data, size_t length)
{
    unsigned char head[4], crc_bytes[4];
    unsigned char *buffer;
    unsigned long crc;

    png_put32(head, (unsigned long)length);
    fwrite(head, 1, 4, file);
    fwrite(kind, 1, 4, file);
    if (length > 0) {
        fwrite(data, 1, length, file);
    }
    buffer = (unsigned char *)malloc(length + 4);
    if (buffer != NULL) {
        memcpy(buffer, kind, 4);
        if (length > 0) {
            memcpy(buffer + 4, data, length);
        }
        crc = png_crc32(buffer, length + 4);
        free(buffer);
    } else {
        crc = 0;
    }
    png_put32(crc_bytes, crc);
    fwrite(crc_bytes, 1, 4, file);
}

static int write_png_rgba(const char *path, int width, int height, const unsigned char *rgba)
{
    static const unsigned char signature[8] = {0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a};
    unsigned char header[13], zlib_header[2] = {0x78, 0x01}, tail[4], block[5], *raw, *idat, *zlib_data;
    size_t raw_length = (size_t)height * ((size_t)width * 4 + 1), zlib_length, at, offset = 0, payload;
    int row, failures = 0;
    FILE *file;

    if (width <= 0 || height <= 0) {
        return 0;
    }
    raw = (unsigned char *)malloc(raw_length);
    if (raw == NULL) {
        return 0;
    }
    for (row = 0; row < height; row++) {
        unsigned char *line = raw + (size_t)row * ((size_t)width * 4 + 1);
        line[0] = 0;
        memcpy(line + 1, rgba + (size_t)row * width * 4, (size_t)width * 4);
    }
    /* One stored deflate block per 65535 bytes, then the Adler-32 checksum. */
    zlib_length = 2 + raw_length + ((raw_length + 65534) / 65535) * 5 + 4;
    zlib_data = (unsigned char *)malloc(zlib_length);
    if (zlib_data == NULL) {
        free(raw);
        return 0;
    }
    zlib_data[offset++] = zlib_header[0];
    zlib_data[offset++] = zlib_header[1];
    at = 0;
    while (at < raw_length) {
        payload = raw_length - at > 65535 ? 65535 : raw_length - at;
        block[0] = (unsigned char)(at + payload >= raw_length ? 1 : 0);
        block[1] = (unsigned char)(payload & 255);
        block[2] = (unsigned char)(payload >> 8);
        block[3] = (unsigned char)(~payload & 255);
        block[4] = (unsigned char)((~payload >> 8) & 255);
        memcpy(zlib_data + offset, block, 5);
        offset += 5;
        memcpy(zlib_data + offset, raw + at, payload);
        offset += payload;
        at += payload;
    }
    png_put32(tail, png_adler32(raw, raw_length));
    memcpy(zlib_data + offset, tail, 4);
    offset += 4;
    file = fopen(path, "wb");
    if (file == NULL) {
        free(raw);
        free(zlib_data);
        return 0;
    }
    fwrite(signature, 1, 8, file);
    png_put32(header, (unsigned long)width);
    png_put32(header + 4, (unsigned long)height);
    header[8] = 8;
    header[9] = 6;
    header[10] = 0;
    header[11] = 0;
    header[12] = 0;
    png_chunk(file, "IHDR", header, sizeof(header));
    png_chunk(file, "IDAT", zlib_data, offset);
    png_chunk(file, "IEND", NULL, 0);
    failures = ferror(file) != 0;
    fclose(file);
    free(raw);
    free(zlib_data);
    return !failures;
}

static int write_png_indexed(const char *path, int width, int height, const unsigned char *indexed,
                             const unsigned char *palette)
{
    static const unsigned char signature[8] = {0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a};
    unsigned char header[13], tRNS = 0, tail[4], block[5], *raw, *zlib_data;
    size_t raw_length = (size_t)height * ((size_t)width + 1), zlib_length, at, offset = 0, payload;
    int row, failures = 0;
    FILE *file;

    if (width <= 0 || height <= 0) {
        return 0;
    }
    raw = (unsigned char *)malloc(raw_length);
    if (raw == NULL) {
        return 0;
    }
    for (row = 0; row < height; row++) {
        unsigned char *line = raw + (size_t)row * ((size_t)width + 1);
        line[0] = 0;
        memcpy(line + 1, indexed + (size_t)row * width, (size_t)width);
    }
    zlib_length = 2 + raw_length + ((raw_length + 65534) / 65535) * 5 + 4;
    zlib_data = (unsigned char *)malloc(zlib_length);
    if (zlib_data == NULL) {
        free(raw);
        return 0;
    }
    zlib_data[offset++] = 0x78;
    zlib_data[offset++] = 0x01;
    at = 0;
    while (at < raw_length) {
        payload = raw_length - at > 65535 ? 65535 : raw_length - at;
        block[0] = (unsigned char)(at + payload >= raw_length ? 1 : 0);
        block[1] = (unsigned char)(payload & 255);
        block[2] = (unsigned char)(payload >> 8);
        block[3] = (unsigned char)(~payload & 255);
        block[4] = (unsigned char)((~payload >> 8) & 255);
        memcpy(zlib_data + offset, block, 5);
        offset += 5;
        memcpy(zlib_data + offset, raw + at, payload);
        offset += payload;
        at += payload;
    }
    png_put32(tail, png_adler32(raw, raw_length));
    memcpy(zlib_data + offset, tail, 4);
    offset += 4;
    file = fopen(path, "wb");
    if (file == NULL) {
        free(raw);
        free(zlib_data);
        return 0;
    }
    fwrite(signature, 1, 8, file);
    png_put32(header, (unsigned long)width);
    png_put32(header + 4, (unsigned long)height);
    header[8] = 8;
    header[9] = 3;
    header[10] = 0;
    header[11] = 0;
    header[12] = 0;
    png_chunk(file, "IHDR", header, sizeof(header));
    png_chunk(file, "PLTE", palette, 768);
    png_chunk(file, "tRNS", &tRNS, 1);
    png_chunk(file, "IDAT", zlib_data, offset);
    png_chunk(file, "IEND", NULL, 0);
    failures = ferror(file) != 0;
    fclose(file);
    free(raw);
    free(zlib_data);
    return !failures;
}

#endif
