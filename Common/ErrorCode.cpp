///
/// @file ErrorCode.cpp
/// @brief Maps ErrorCode values to short text for logging.
///

#include <sparq/Common/ErrorCode.hpp>

namespace sparq
{
    char const* describe(ErrorCode code) noexcept
    {
        switch (code)
        {
            case ErrorCode::Unknown:
            {
                return "unknown error";
            }
            case ErrorCode::InvalidArgument:
            {
                return "invalid argument";
            }
            case ErrorCode::NotReady:
            {
                return "not ready";
            }
            case ErrorCode::NotSupported:
            {
                return "not supported";
            }
            case ErrorCode::Busy:
            {
                return "busy";
            }
            case ErrorCode::Timeout:
            {
                return "timeout";
            }
            case ErrorCode::NoAcknowledge:
            {
                return "no acknowledge";
            }
            case ErrorCode::UnexpectedDevice:
            {
                return "unexpected device";
            }
            case ErrorCode::ChecksumMismatch:
            {
                return "checksum mismatch";
            }
            case ErrorCode::BufferTooSmall:
            {
                return "buffer too small";
            }
            case ErrorCode::NotFound:
            {
                return "not found";
            }
            case ErrorCode::StorageFull:
            {
                return "storage full";
            }
        }
        return "unknown error";
    }
}
