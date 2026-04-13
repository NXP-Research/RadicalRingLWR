# Radical Ring Learning With Rounding (RR-LWR)

## Author
**Joost Renes, NXP Semiconductors** (joost.renes@nxp.com)

Please get in touch for questions or suggestions.

## Description

This repository contains **reference** implementations for a KEM and digital signature scheme based on Radical Ring Learning With Rounding (RR-LWR).
They form the basis of algorithm submissions to the Next-generation Commercial Cryptographic Algorithms Program (NGCC) hosted by the Institute of Commercial Cryptography Standards (ICCS). Special features include:

* Hardness is based on the Ring Learning With **Rounding** (LWR) problem, together with SIS for the signature scheme.
* The ring is selected to be a [Radical Ring](https://eprint.iacr.org/2026/098) (RR), providing improved flexibility in the parameter selection at lower cost than Module-LWR.
* All distributions are selected to be uniform without a need for rejection sampling.
* All moduli are chosen to be powers of two to minimize the implementation complexity, in particular for protection against side-channel and fault attacks. Flexibility is still available for the implementation, where NTTs can be used if they are the optimal choice for the platform. This reference implementation does use NTTs, though it is not mandatory.

The implementations are not intended for production environments, nor do they guarantee protection against implementation attacks.

## Build instructions

Both algorithms include 128, 256 and 512-bit security levels, replacing `xxx` below by either of the three will work. To produce KATs the macro `OUTPUT_BLANK_TEST_VECTORS` should be set to 0 in `kem.h` or `sign.h` respectively.
The signature scheme contains several heuristic parameters such as the number of rejected rounds, the number of hints, etc. To compute these values the macro `MEASURE_HEURISTICS` should be defined in `parameters.h`, which will ensure that
they are output by `test/test_SIGNxxx`.

### KEM

* `make` builds all executables;
* `make test/test_KEMxxx` builds the high-level KEM tests which can be run from the `test` folder;
* `make test/test_speed_KEMxxx` builds the high-level KEM benchmarks which can be run from the `test` folder;
* `make test/unit_tests_KEMxxx` builds the KEM unit tests which can be run from the `test` folder;
* `make KAT/KAT_KEMxxx` builds the KAT generation files that can be run from the `KAT`  folder and produce the output in `output/`.

### Signature

* `make` builds all executables;
* `make test/test_SIGNxxx` builds the high-level signature tests which can be run from the `test` folder;
* `make test/test_speed_SIGNxxx` builds the high-level KEM benchmarks which can be run from the `test` folder;
* `make test/unit_tests_SIGNxxx` builds the signature unit tests which can be run from the `test` folder;
* `make KAT/KAT_SIGNxxx` builds the KAT generation files that can be run from the `KAT`  folder and produce the output in `output/`.
