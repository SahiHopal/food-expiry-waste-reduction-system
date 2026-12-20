#ifndef STATUS_H
#define STATUS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Common result codes returned by almost every function. */
typedef enum {
    RC_OK = 0,
    RC_ERR_NULL,
    RC_ERR_INVALID,
    RC_ERR_DUPLICATE,
    RC_ERR_NOT_FOUND,
    RC_ERR_FULL,
    RC_ERR_EMPTY,
    RC_ERR_INPUT,
    RC_ERR_FILE_OPEN,
    RC_ERR_FILE_IO,
    RC_ERR_FILE_FORMAT
} ResultCode;

/* Returns a human-readable message for a result code. */
const char *resultMessage(ResultCode code);

#ifdef __cplusplus
}
#endif

#endif
