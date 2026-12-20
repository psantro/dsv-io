#ifndef DSV_WRITER_H
#define DSV_WRITER_H

/**
 * @brief Dummy function pointer for writing DSV data.
 *
 */
typedef int (*dsv_writer_dummy_fn_t)(void);

/* Compatibility alias for the former writer function type. */
typedef dsv_writer_dummy_fn_t dsvio_dummy_write_dsv_t;

#endif /* DSV_WRITER_H */
