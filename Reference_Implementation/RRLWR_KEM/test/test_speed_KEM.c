/* 
 * Copyright 2026 NXP
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "cpucycles.h"
#include "speed_print.h"
#include "drng.h"
#include "parameters.h"
#include "fprime.h"
#include "poly.h"
#include "ring.h"
#include "pke.h"
#include "kem.h"

#define NUMBER_OF_TESTS 1000
uint64_t t[NUMBER_OF_TESTS];

#define RNG_SEED_LENGTH 32
DRNG_ctx drng_algorithm;

extern int32_t rrlwr_pke_zetas[RRLWR_N];

int main() {

  poly f, g, h;
  ring_element r, a, s;
  unsigned char seedA[RRLWR_PKE_SEED_A_LEN];
  unsigned char seedS[RRLWR_SEED_S_LEN];
  unsigned char seedSp[RRLWR_SEED_S_LEN];
  unsigned char sk[RRLWR_PKE_SK_LEN];
  unsigned char pk[RRLWR_PKE_PK_LEN];
  unsigned char ct[RRLWR_PKE_CT_LEN];
  unsigned char m[RRLWR_PKE_MESSAGE_LEN];
  unsigned char mp[RRLWR_PKE_MESSAGE_LEN];
  unsigned char kem_sk[RRLWR_KEM_SK_LEN];
  unsigned char kem_pk[RRLWR_KEM_PK_LEN];
  unsigned char kem_ct[RRLWR_KEM_CT_LEN];
  unsigned char ss[RRLWR_KEM_SS_LEN];
  unsigned long long length;

  /* Initialize RNG*/
  const unsigned char seed[RNG_SEED_LENGTH] = {0};
  init_random_number(&drng_algorithm, seed, RNG_SEED_LENGTH);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    poly_ntt32(&f, RRLWR_PKE_PRIME, RRLWR_PKE_PRIMEINV, rrlwr_pke_zetas);
    t[i] = cpucycles();
  }
  print_results("poly_ntt32: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    poly_invntt32(&f, RRLWR_PKE_PRIME, RRLWR_PKE_PRIMEINV, RRLWR_NTTINV_FINALCONST, rrlwr_pke_zetas);
    t[i] = cpucycles();
  }
  print_results("poly_invntt32: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    poly_basemul32(&h, &f, &g, RRLWR_PKE_PRIME, RRLWR_PKE_PRIMEINV);
    t[i] = cpucycles();
  }
  print_results("poly_basemul32: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    poly_add32(&h, &f, &g, RRLWR_PKE_PRIME);
    t[i] = cpucycles();
  }
  print_results("poly_add32: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    for(unsigned int j=0;j<RRLWR_N;j++) {
      h.coeffs[j] = f.coeffs[j] + g.coeffs[j];
    }
    t[i] = cpucycles();
  }
  print_results("poly_add: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    poly_sub32(&h, &f, &g, RRLWR_PKE_PRIME);
    t[i] = cpucycles();
  }
  print_results("poly_sub32: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    ring_mul32(r.x, &a, &s, RRLWR_K, RRLWR_PKE_PRIME, RRLWR_PKE_PRIMEINV, RRLWR_NTTINV_FINALCONST, RRLWR_KEM_RMODPRIME, RRLWR_KEM_2RMODPRIME, rrlwr_pke_zetas);
    t[i] = cpucycles();
  }
  print_results("ring_mul32 (full): ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    ring_mul32(r.x, &a, &s, 1, RRLWR_PKE_PRIME, RRLWR_PKE_PRIMEINV, RRLWR_NTTINV_FINALCONST, RRLWR_KEM_RMODPRIME, RRLWR_KEM_2RMODPRIME, rrlwr_pke_zetas);
    t[i] = cpucycles();
  }
  print_results("ring_mul32 (1 coefficient): ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    pke_keygen(pk, sk, seedA, seedS);
    t[i] = cpucycles();
  }
  print_results("pke_keygen: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    pke_encrypt(ct, pk, m, seedSp);
    t[i] = cpucycles();
  }
  print_results("pke_encrypt: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    pke_decrypt(mp, ct, sk);
    t[i] = cpucycles();
  }
  print_results("pke_decrypt: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    kem_keygen(kem_pk, &length, kem_sk, &length);
    t[i] = cpucycles();
  }
  print_results("kem_keygen: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    kem_enc(kem_pk, RRLWR_KEM_PK_LEN, ss, &length, kem_ct, &length);
    t[i] = cpucycles();
  }
  print_results("kem_encaps: ", t, NUMBER_OF_TESTS);

  for(unsigned int i=0;i<NUMBER_OF_TESTS;i++) {
    kem_dec(kem_sk, RRLWR_KEM_SK_LEN, kem_ct, RRLWR_KEM_CT_LEN, ss, &length);
    t[i] = cpucycles();
  }
  print_results("kem_decaps: ", t, NUMBER_OF_TESTS);
}