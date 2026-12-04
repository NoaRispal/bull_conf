#include "challenges.h"
#include "portals4.h"
#include "portals4_ext.h"
#include "ptlctf.h"

#define PTLCTF_CHLG_PT 1

/* PUT operation */

void ptlctf_student_challenge_1(struct ptlctf_ctx *ctx) {
  int rc;
  ptl_handle_ni_t nih;
  ptl_handle_eq_t eqh;
  ptl_pt_index_t pte;


  nih = ptlctf_get_ni_handle(ctx);

  /* TODO: Allocate the EQ */
  eqh = PTL_INVALID_HANDLE;

  rc = PtlPTAlloc(nih, 0, eqh, PTLCTF_CHLG_PT, &pte);
  if (rc != PTL_OK) {
    PTLCTF_ERR("PtlPTAlloc failed: %s\n", PtlToStr(rc, PTL_STR_ERROR));
    return;
  }

}
