#include "status.h"

const char *resultMessage(ResultCode code)
{
    switch (code) {
    case RC_OK:              return "Operation successful.";
    case RC_ERR_NULL:        return "Internal error: null argument.";
    case RC_ERR_INVALID:     return "Invalid value.";
    case RC_ERR_DUPLICATE:   return "A record with this ID already exists.";
    case RC_ERR_NOT_FOUND:   return "Record not found.";
    case RC_ERR_FULL:        return "Storage is full.";
    case RC_ERR_EMPTY:       return "There are no records.";
    case RC_ERR_INPUT:       return "Input ended unexpectedly.";
    case RC_ERR_FILE_OPEN:   return "Could not open the file.";
    case RC_ERR_FILE_IO:     return "File read/write error.";
    case RC_ERR_FILE_FORMAT: return "File content is invalid.";
    default:                 return "Unknown error.";
    }
}
