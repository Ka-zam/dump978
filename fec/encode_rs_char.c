/* General purpose Reed-Solomon encoder for 8-bit symbols or less
 * Copyright 2003 Phil Karn, KA9Q
 * May be used under the terms of the GNU Lesser General Public License (LGPL)
 */

#include <string.h>
#include "char.h"
#include "rs-common.h"

void encode_rs_char(void *p, data_t *data, data_t *parity) {
  struct rs *rs = (struct rs *)p;
  int i, j;
  data_t feedback;

  memset(parity, 0, rs->nroots * sizeof(data_t));

  for (i = 0; i < rs->nn - rs->nroots - rs->pad; i++) {
    feedback = rs->index_of[data[i] ^ parity[0]];
    if (feedback != rs->nn) {
      for (j = 1; j < rs->nroots; j++)
        parity[j] ^= rs->alpha_to[modnn(rs, feedback + rs->genpoly[rs->nroots - j])];
    }
    memmove(&parity[0], &parity[1], sizeof(data_t) * (rs->nroots - 1));
    if (feedback != rs->nn)
      parity[rs->nroots - 1] = rs->alpha_to[modnn(rs, feedback + rs->genpoly[0])];
    else
      parity[rs->nroots - 1] = 0;
  }
}
