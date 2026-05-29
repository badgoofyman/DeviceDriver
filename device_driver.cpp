#include "device_driver.h"

DeviceDriver::DeviceDriver(FlashMemoryDevice *hardware) : m_hardware(hardware)
{}

unsigned char DeviceDriver::hw_read(long address) {
    return m_hardware->read(address);
}
void DeviceDriver::hw_write(long address, unsigned char data) {
    m_hardware->write(address, (unsigned char)data);
}

int DeviceDriver::read(long address)
{
    const int READ_VERIFY_CNT = 4;
    unsigned char read_value = hw_read(address);
    for (int i = 0; i < READ_VERIFY_CNT; i++) {
        unsigned char read_again = hw_read(address);
        if (read_value != read_again)
            throw ReadFailException("읽은 값이 일치하지 않습니다.");
    }

    return (int)(read_value);
}

void DeviceDriver::write(long address, int data)
{
    unsigned char read_val = hw_read(address);
    if (read_val != 0xFF)   throw WriteFailException("지워지지 않았습니다.");
    hw_write(address, (unsigned char)data);
}
