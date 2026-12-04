#ifndef _PTLCTF_H_
#define _PTLCTF_H_

#include <portals4.h>
#include <portals4_ext.h>
#include <stdint.h>
#include <stdio.h>

struct ptlctf_ctx;

static const uint8_t PTLCTF_INVALID_CHALLENGE = (~0);

#define PTLCTF_ERR(_fmt, ...)                                                  \
  do {                                                                         \
    fprintf(stderr, "%s: " _fmt, __func__, ##__VA_ARGS__);                     \
  } while (0)

#define PTLCTF_INFO(_fmt, ...)                                                 \
  do {                                                                         \
    fprintf(stdout, "%s: " _fmt, __func__, ##__VA_ARGS__);                     \
  } while (0)

struct ptlctf_ctx *ptlctf_init_client(void);
struct ptlctf_ctx *ptlctf_init_server(const char *email);
void ptlctf_fini(struct ptlctf_ctx *ctx);

int ptlctf_start_challenge(struct ptlctf_ctx *ctx, uint8_t challenge);
uint8_t ptlctf_get_challenge_id(struct ptlctf_ctx *ctx);
int ptlctf_notify_challenge_ready(struct ptlctf_ctx *ctx);

ptl_handle_ni_t ptlctf_get_ni_handle(struct ptlctf_ctx *ctx);
ptl_process_t ptlctf_get_server_id(struct ptlctf_ctx *ctx);
const char *ptlctf_get_email(struct ptlctf_ctx *ctx);

#define PTLCTF_FLAG_SIZE 8
void ptlctf_display_flag(uint8_t *flag);

/* Per-challenge shared constants */
#define PTLCTF_CH5_NR_OPS PTLCTF_FLAG_SIZE
#define PTLCTF_CH5_OP_SIZE (PTLCTF_FLAG_SIZE / PTLCTF_CH5_NR_OPS)

#define PTLCTF_CH6_NR_OPS PTLCTF_FLAG_SIZE
#define PTLCTF_CH6_OP_SIZE (PTLCTF_FLAG_SIZE / PTLCTF_CH6_NR_OPS)
#define PTLCTF_CH6_BUF_SIZE 256

#define PTLCTF_CH8_TOTAL_COUNT_TARGET 256
#define PTLCTF_CH8_MAX_CHUNK_SIZE 32

#define PTLCTF_CH9_STRIDE 1024

#endif /* _PTLCTF_H_ */
