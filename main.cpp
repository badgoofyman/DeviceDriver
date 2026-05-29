#include "gmock/gmock.h"
#include "device_driver.h"

using namespace testing;

class MockFlashMemory : public FlashMemoryDevice
{
public:
	MOCK_METHOD(unsigned char, read, (long), (override));
	MOCK_METHOD(void, write, (long, unsigned char), (override));
};


//TEST(DeviceDriver, ReadFromHW) {
//	// TODO : replace hardware with a Test Double
//	FlashMemoryDevice* hardware = nullptr;
//	DeviceDriver driver{ hardware };
//	int data = driver.read(0xFF);
//	EXPECT_EQ(0, data);
//}

TEST(DeviceDriver, ReadOK) {
	MockFlashMemory fm;
	DeviceDriver driver{ &fm };
	EXPECT_CALL(fm, read(0x55))
		.Times(5)
		.WillRepeatedly(Return(0xAA));
	EXPECT_EQ(driver.read(0x55), 0xAA);
}

TEST(DeviceDriver, ReadFail) {
	MockFlashMemory fm;
	DeviceDriver driver{ &fm };
	EXPECT_CALL(fm, read(0x55))
		.WillOnce(Return(0xAA))
		.WillOnce(Return(0xAA))
		.WillOnce(Return(0xAA))
		.WillOnce(Return(0xAA))
		.WillOnce(Return(0xAB));
	EXPECT_THROW(driver.read(0x55), ReadFailException);
}

TEST(DeviceDriver, WriteOK) {
	MockFlashMemory fm;
	DeviceDriver driver{ &fm };
	EXPECT_CALL(fm, read(0x55))
		.Times(AtLeast(1))
		.WillRepeatedly(Return(0xFF));
	EXPECT_CALL(fm, write(0x55, 0x00)).Times(1);
	driver.write(0x55, 0x00);
}

TEST(DeviceDriver, WriteFail) {
	MockFlashMemory fm;
	DeviceDriver driver{ &fm };
	EXPECT_CALL(fm, read(0x55))
		.Times(AtLeast(1))
		.WillRepeatedly(Return(0xAA));
	EXPECT_CALL(fm, write(0x55, 0x00)).Times(0);
	EXPECT_THROW(driver.write(0x55, 0x00), WriteFailException);
}

int main() {
	::testing::InitGoogleMock();
	return RUN_ALL_TESTS();
}
