#include "challenges.h"

#define PTLCTF_CHLG_PT 1

/* GET operation */

void ptlctf_student_challenge_0(struct ptlctf_ctx *ctx) {
  int rc;
  ptl_handle_ni_t nih;
  ptl_process_t server_id;
  ptl_handle_eq_t eqh;
  ptl_handle_md_t mdh;
  ptl_md_t md = {};
  ptl_event_t event = {};
  uint8_t flag[PTLCTF_FLAG_SIZE];

  nih = ptlctf_get_ni_handle(ctx);
  server_id = ptlctf_get_server_id(ctx);

  rc = PtlEQAlloc(nih, 128, &eqh);
  if (rc != PTL_OK) {
    PTLCTF_ERR("PtlEQAlloc failed: %s\n", PtlToStr(rc, PTL_STR_ERROR));
    return;
  }

  /* TODO: à modifier */
  PtlInit();
  memset(flag, 0, sizeof flag);
  md.start     = flag;
  md.length    = sizeof flag - 1;       
  md.options   = 0;                   
  md.eq_handle = eqh;
  md.ct_handle = PTL_CT_NONE;
  PtlMDBind(nih,md,mdh);
  PtlGet(mdh,0,md.length,server_id,PTLCTF_CHLG_PT,0,0,NULL);

  rc = PtlEQWait(eqh , &event);
  if (rc != PTL_OK) {
    PTLCTF_ERR("PtlEQWait failed: %s\n", PtlToStr(rc,PTL_STR_ERROR));
    return;
  }

  if (event.type != PTL_EVENT_REPLY || event.ni_fail_type !=
    PTL_NI_OK) {
    PTLCTF_ERR("Invalid event: type %s, fail_type %s\n",
    PtlToStr(event.type , PTL_STR_EVENT),
    PtlToStr(event.ni_fail_type , PTL_STR_FAIL_TYPE));
    return;
  }

  printf("GET operation completed (%ld bytes)\n", event.mlength);
  ptlctf_display_flag(flag);

  return;
}
