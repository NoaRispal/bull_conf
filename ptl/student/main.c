#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "challenges/challenges.h"
#include "ptlctf.h"

static const ptlctf_student_challenge_fn PTLCTF_CHALLENGES[] = {
    ptlctf_student_challenge_0,
    ptlctf_student_challenge_1,
    ptlctf_student_challenge_2,
    ptlctf_student_challenge_3,
    ptlctf_student_challenge_4,
    ptlctf_student_challenge_5,
    ptlctf_student_challenge_6,
    ptlctf_student_challenge_7,
    ptlctf_student_challenge_8,
    ptlctf_student_challenge_9,
    ptlctf_student_challenge_10,
};

static uint8_t parse_challenge_id(int argc, char *argv[]) {
  long value;

  if (argc != 2) {
    PTLCTF_ERR("Usage: %s <challenge_id>\n", argv[0]);
    exit(1);
  }

  value = strtol(argv[1], NULL, 0);
  if (value < 0 || value > 255) {
    PTLCTF_ERR("Error, challenge id invalid\n");
    exit(1);
  }

  return (uint8_t)value;
}

int main(int argc, char *argv[]) {
  struct ptlctf_ctx *ctx = NULL;
  uint8_t challenge;
  int rc;

  challenge = parse_challenge_id(argc, argv);

  ctx = ptlctf_init_client();
  if (ctx == 0)
    return 1;

  rc = ptlctf_start_challenge(ctx, challenge);
  if (rc != 0) {
    PTLCTF_ERR("Failed to start challenge %u\n", challenge);
    goto out;
  }

  PTLCTF_CHALLENGES[challenge](ctx);

out:
  ptlctf_fini(ctx);

  return 0;
}
