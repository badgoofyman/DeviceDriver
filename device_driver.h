#pragma once
#include <stdexcept>
#include "flash_memory_device.h"

class ReadFailException : public std::exception {
public:
    explicit ReadFailException(char const* msg) : exception(msg) {}
};

class WriteFailException : public std::exception {
public:
    explicit WriteFailException(char const* msg) : exception(msg) {}
};

class DeviceDriver
{
public:
    DeviceDriver(FlashMemoryDevice *hardware);
    int read(long address);
    void write(long address, int data);

protected:
    unsigned char hw_read(long address);
    void hw_write(long address, unsigned char data);

    FlashMemoryDevice *m_hardware;
};
