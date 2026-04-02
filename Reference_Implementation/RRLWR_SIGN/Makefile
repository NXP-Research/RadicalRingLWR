CC = gcc
CFLAGS += -O3
CFLAGS += -Wall -Wextra -Wpedantic -Wmissing-prototypes -Wredundant-decls \
  -Wshadow -Wpointer-arith -fomit-frame-pointer
RM = /bin/rm

BASE_FOLDER = .
ARITH_FOLDER = ./../RRLWR_KEM/arith
UTILS_FOLDER = ./../RRLWR_KEM/utils
INCLUDES = $(UTILS_FOLDER)
SOURCES_RRLWR = $(ARITH_FOLDER)/fprime.c $(ARITH_FOLDER)/poly.c $(ARITH_FOLDER)/ring.c $(ARITH_FOLDER)/packing.c $(ARITH_FOLDER)/uniform.c sign_ring.c sign.c crt.c
SOURCES = $(SOURCES_RRLWR)
HEADERS_RRLWR = $(ARITH_FOLDER)/fprime.h $(ARITH_FOLDER)/poly.h $(ARITH_FOLDER)/ring.h $(ARITH_FOLDER)/packing.h $(ARITH_FOLDER)/uniform.h parameters.h sign_ring.h sign.h crt.h
HEADERS = $(HEADERS_RRLWR)

.PHONY: all test clean

all: test speed KAT

test: \
  test/test_SIGN128 \
  test/test_SIGN256 \
  test/test_SIGN512 \
  test/unit_tests_SIGN128 \
  test/unit_tests_SIGN256 \
  test/unit_tests_SIGN512 \

speed: \
  test/test_speed_SIGN128 \
  test/test_speed_SIGN256 \
  test/test_speed_SIGN512 \

KAT: \
  KAT/KAT_SIGN128 \
  KAT/KAT_SIGN256 \
  KAT/KAT_SIGN512 \

test/test_SIGN128: $(SOURCES) $(HEADERS) test/test_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=128 -DMEASURE_HEURISTICS $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/test_SIGN.c -o $@

test/test_SIGN256: $(SOURCES) $(HEADERS) test/test_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=256 -DMEASURE_HEURISTICS $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/test_SIGN.c -o $@

test/test_SIGN512: $(SOURCES) $(HEADERS) test/test_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=512 -DMEASURE_HEURISTICS $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/test_SIGN.c -o $@

test/unit_tests_SIGN128: $(SOURCES) $(HEADERS) test/unit_tests_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=128 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/unit_tests_SIGN.c -o $@

test/unit_tests_SIGN256: $(SOURCES) $(HEADERS) test/unit_tests_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=256 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/unit_tests_SIGN.c -o $@

test/unit_tests_SIGN512: $(SOURCES) $(HEADERS) test/unit_tests_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=512 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/unit_tests_SIGN.c -o $@

test/test_speed_SIGN128: $(SOURCES) $(HEADERS) test/cpucycles.h test/cpucycles.c test/speed_print.c test/speed_print.h test/test_speed_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=128 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/cpucycles.c test/speed_print.c test/test_speed_SIGN.c -o $@

test/test_speed_SIGN256: $(SOURCES) $(HEADERS) test/cpucycles.h test/cpucycles.c test/speed_print.c test/speed_print.h test/test_speed_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=256 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/cpucycles.c test/speed_print.c test/test_speed_SIGN.c -o $@

test/test_speed_SIGN512: $(SOURCES) $(HEADERS) test/cpucycles.h test/cpucycles.c test/speed_print.c test/speed_print.h test/test_speed_SIGN.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=512 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c test/cpucycles.c test/speed_print.c test/test_speed_SIGN.c -o $@

KAT/KAT_SIGN128: $(SOURCES) $(HEADERS) KAT/KAT_SIG.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=128 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c KAT/KAT_SIG.c -o $@

KAT/KAT_SIGN256: $(SOURCES) $(HEADERS) KAT/KAT_SIG.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=256 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c KAT/KAT_SIG.c -o $@

KAT/KAT_SIGN512: $(SOURCES) $(HEADERS) KAT/KAT_SIG.c
	$(CC) -I$(BASE_FOLDER) -I$(UTILS_FOLDER) -I$(ARITH_FOLDER) -DRRLWR_SECURITY_LEVEL=512 $(CFLAGS) $(SOURCES) $(UTILS_FOLDER)/auxfunc.c $(UTILS_FOLDER)/drng.c KAT/KAT_SIG.c -o $@

clean:
	-$(RM) -f test/test_SIGN128
	-$(RM) -f test/test_SIGN256
	-$(RM) -f test/test_SIGN512
	-$(RM) -f test/unit_tests_SIGN128
	-$(RM) -f test/unit_tests_SIGN256
	-$(RM) -f test/unit_tests_SIGN512
	-$(RM) -f test/test_speed_SIGN128
	-$(RM) -f test/test_speed_SIGN256
	-$(RM) -f test/test_speed_SIGN512
	-$(RM) -f KAT/KAT_SIGN128
	-$(RM) -f KAT/KAT_SIGN256
	-$(RM) -f KAT/KAT_SIGN512
	-$(RM) -Rf output
