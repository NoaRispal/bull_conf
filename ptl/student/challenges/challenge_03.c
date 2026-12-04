#include <string.h>

#include "challenges.h"
#include "portals4.h"
#include "portals4_ext.h"
#include "ptlctf.h"

#define PTLCTF_CHLG_PT 1

/* PUT operation no truncation */

void ptlctf_student_challenge_3(struct ptlctf_ctx *ctx) {
  int rc;
  ptl_handle_ni_t nih;
  ptl_handle_eq_t eqh;
  ptl_pt_index_t pte;

  uint8_t flag[PTLCTF_FLAG_SIZE];

  /* Ne pas modifier les options */
  ptl_me_t me = {
      .options = PTL_ME_OP_PUT | PTL_ME_NO_TRUNCATE,
      .match_id.phys.nid = PTL_NID_ANY,
      .match_id.phys.pid = PTL_PID_ANY,
      .uid = PTL_UID_ANY,
      .start = flag,
      .length = sizeof(flag),
  };
  ptl_handle_me_t meh;

  /* TODO: à modifier */
  (void)me;
  (void)meh;

  nih = ptlctf_get_ni_handle(ctx);

  /* TODO: Allocate the EQ */
  eqh = PTL_INVALID_HANDLE;

  rc = PtlPTAlloc(nih, 0, eqh, PTLCTF_CHLG_PT, &pte);
  if (rc != PTL_OK) {
    PTLCTF_ERR("PtlPTAlloc failed: %s\n", PtlToStr(rc, PTL_STR_ERROR));
    return;
  }

}
