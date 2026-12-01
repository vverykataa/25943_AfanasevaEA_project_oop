#include <gtest/gtest.h>
#include <stdexcept>
#include "models/AttendanceRecord.h"

TEST(AttendanceRecordTest, CreateRecord)
{
    AttendanceRecord record(
        1, 2, AttendanceStatus::Present
    );

    EXPECT_EQ(record.getStudentId(), 1);
    EXPECT_EQ(record.getLessonId(), 2);
    EXPECT_EQ(record.getStatus(), AttendanceStatus::Present);
}

TEST(AttendanceRecordTest, DefaultStatus)
{
    AttendanceRecord record(1, 2);

    EXPECT_EQ(
        record.getStatus(),
        AttendanceStatus::NotMarked
    );
}

TEST(AttendanceRecordTest, ChangeStatus)
{
    AttendanceRecord record(1, 2);

    record.setStatus(AttendanceStatus::Present);
    EXPECT_EQ(record.getStatus(), AttendanceStatus::Present);

    record.setStatus(AttendanceStatus::Absent);
    EXPECT_EQ(record.getStatus(), AttendanceStatus::Absent);

    record.setStatus(AttendanceStatus::Late);
    EXPECT_EQ(record.getStatus(), AttendanceStatus::Late);

    record.setStatus(AttendanceStatus::Excused);
    EXPECT_EQ(record.getStatus(), AttendanceStatus::Excused);

    record.setStatus(AttendanceStatus::NotMarked);
    EXPECT_EQ(record.getStatus(), AttendanceStatus::NotMarked);
}

TEST(AttendanceRecordTest, InvalidId)
{
    EXPECT_THROW(
        AttendanceRecord(0, 2),
        std::invalid_argument
    );

    EXPECT_THROW(
        AttendanceRecord(1, 0),
        std::invalid_argument
    );
}

TEST(AttendanceRecordTest, InvalidStatus)
{
    AttendanceRecord record(
        1, 2, AttendanceStatus::Present
    );

    EXPECT_THROW(
        record.setStatus(static_cast<AttendanceStatus>(100)),
        std::invalid_argument
    );

    EXPECT_EQ(record.getStatus(), AttendanceStatus::Present);
}