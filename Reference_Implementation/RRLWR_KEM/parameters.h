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

#ifndef PARAMETERS_H
#define PARAMETERS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

  #ifndef RRLWR_SECURITY_LEVEL
  #define RRLWR_SECURITY_LEVEL 128
  #endif

  // Algorithm parameters (should not be changed)
  #if (RRLWR_SECURITY_LEVEL == 128)
    #define RRLWR_N                   (128)
    #define RRLWR_K                   (5)
    #define RRLWR_PKE_ELL             (1)
    #define RRLWR_PKE_LOGQ            (13)
    #define RRLWR_PKE_LOGP            (11)
    #define RRLWR_PKE_LOGT            (3)
    #define RRLWR_PKE_LOG_ETA         (1)
  #elif (RRLWR_SECURITY_LEVEL == 256)
    #define RRLWR_N                   (128)
    #define RRLWR_K                   (9)
    #define RRLWR_PKE_ELL             (2)
    #define RRLWR_PKE_LOGQ            (13)
    #define RRLWR_PKE_LOGP            (11)
    #define RRLWR_PKE_LOGT            (3)
    #define RRLWR_PKE_LOG_ETA         (1)
  #elif (RRLWR_SECURITY_LEVEL == 512)
    #define RRLWR_N                   (128)
    #define RRLWR_K                   (17)
    #define RRLWR_PKE_ELL             (4)
    #define RRLWR_PKE_LOGQ            (13)
    #define RRLWR_PKE_LOGP            (11)
    #define RRLWR_PKE_LOGT            (8)
    #define RRLWR_PKE_LOG_ETA         (1)
  #endif

  #define RRLWR_PKE_SEED_A_LEN        (64)
  #define RRLWR_SEED_S_LEN            (64)
  #define RRLWR_PKE_P                 ((int32_t)1 << RRLWR_PKE_LOGP)
  #define RRLWR_PKE_PACKED_POLYQ_LEN  (RRLWR_PKE_LOGQ*RRLWR_N/8)
  #define RRLWR_PKE_PACKED_POLYP_LEN  (RRLWR_PKE_LOGP*RRLWR_N/8)
  #define RRLWR_PKE_PACKED_POLYT_LEN  (RRLWR_PKE_LOGT*RRLWR_N/8)
  #define RRLWR_PKE_PACKED_POLY1_LEN  (RRLWR_N/8)
  #define RRLWR_PACKED_POLY2_LEN      (2*RRLWR_N/8)
  #define RRLWR_PACKED_POLY11_LEN     (11*RRLWR_N/8)

  #define RRLWR_PKE_MESSAGE_LEN       (RRLWR_PKE_ELL*RRLWR_N/8)
  #define RRLWR_PKE_SK_LEN            (RRLWR_K*RRLWR_PACKED_POLY2_LEN)
  #define RRLWR_PKE_PK_LEN            (RRLWR_PKE_SEED_A_LEN + RRLWR_K*RRLWR_PKE_PACKED_POLYP_LEN)
  #define RRLWR_PKE_CT_LEN            (RRLWR_PKE_ELL*RRLWR_PKE_PACKED_POLYT_LEN + RRLWR_K*RRLWR_PKE_PACKED_POLYP_LEN)

  #define RRLWR_KEM_SEED_Z_LEN        (RRLWR_PKE_MESSAGE_LEN)
  #define RRLWR_KEM_HPK_LEN           (RRLWR_PKE_MESSAGE_LEN)
  #define RRLWR_KEM_SS_LEN            (RRLWR_PKE_MESSAGE_LEN)
  #define RRLWR_KEM_SK_LEN            (RRLWR_PKE_SK_LEN + RRLWR_PKE_PK_LEN + RRLWR_KEM_HPK_LEN + RRLWR_KEM_SEED_Z_LEN)
  #define RRLWR_KEM_PK_LEN            (RRLWR_PKE_PK_LEN)
  #define RRLWR_KEM_CT_LEN            (RRLWR_PKE_CT_LEN)

  // Define hash functions
  #define RRLWR_XOF(output, output_len, input, input_len) \
          pseudoXOF(8*(output_len), input, 8*(input_len), output)
  #define RRLWR_KEM_HASH_F(output, input, input_len) \
          pseudoXOF(8*(RRLWR_KEM_HPK_LEN), input, 8*(input_len), output)
  #define RRLWR_KEM_HASH_G(output, output_len, input, input_len) \
          pseudoXOF(8*(output_len), input, 8*(input_len), output)
  #define RRLWR_KEM_HASH_H(output, output_len, input, input_len) \
          pseudoXOF(8*(output_len), input, 8*(input_len), output)
  #define GENERATE_RANDOM_BYTES(output, output_len, ctx) \
          get_random_number(ctx, output, 8*(output_len))

  // The choice of prime for the arithmetic does not affect the algorithm, only the implementation.
  // The prime must be selected so that it is greater than the max coefficient of A*s, which lies in [-2*q*n*k, q*n*k].
  // This means log(prime) > log(3*2**13*128*17+1) = 25.67 to work for all parameter sets.
  #define RRLWR_PKE_PRIME             (0x3ffff401)
  #define RRLWR_PKE_PRIMEINV          (0x7f6ff3ff) // -prime^-1 mod R
  #define RRLWR_KEM_RMODPRIME         (0x2ffc)     // R mod prime
  #define RRLWR_KEM_2RMODPRIME        (0x5ff8)     // 2*R mod prime
  #define RRLWR_NTTINV_FINALCONST     (0x3811f281) // R^2 / N
  // Roots of unity for the NTT stored in Montgomery domain
  #define RRLWR_KEM_ZETAS             {12284, 651012110, 115897359, 876134940, 128515068, 322443116, 124543034, 848636641, 238586962, 520911081, 544896196, 519198504, 833952775, 15066104, 947398627, 710042951, 11425191, 517910327, 51817609, 179193602, 952188272, 740370798, 554763262, 406760793, 45712337, 882413254, 435074378, 842922213, 937276772, 157679385, 403413008, 694365785, 683771034, 550574670, 1071335921, 989591926, 1034091780, 231403302, 513501017, 1657603, 743663029, 243823498, 288956839, 92982968, 926799550, 870792935, 992395271, 41327229, 396374565, 39300854, 223462565, 883439786, 185715445, 865768687, 1027924322, 925215846, 252663602, 39044844, 116788368, 700295647, 401062163, 635211660, 785032831, 204732420, 73806813, 294795197, 712456040, 512649504, 517790188, 963124954, 704823890, 952569616, 9425753, 306442698, 1047446348, 480704905, 677076609, 639145710, 507303798, 101591082, 802023280, 970032156, 624931089, 521509949, 671137719, 766692579, 384343625, 994936409, 71358754, 194275568, 247618763, 1068370128, 415474482, 31804495, 752677397, 645160216, 96529088, 751109185, 221826094, 610640997, 279493208, 913635270, 518841428, 855001618, 959593256, 735080939, 270871620, 218959877, 317677775, 215236043, 1008157079, 901382113, 319254188, 214494890, 965857854, 1010148166, 270855011, 366148510, 931425093, 120055347, 159609280, 891424659, 640894573, 1073268530, 832768060, 718585836, 1058677245, 687329677}

  #define PRECOMPUTE_TWIST

  #ifdef PRECOMPUTE_TWIST
    extern int32_t precomputed_twist[RRLWR_N];
  #endif

#ifdef __cplusplus
}
#endif

#endif