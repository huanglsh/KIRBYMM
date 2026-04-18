CC = clang
CXX = clang++

ARCH = ar
ARCHFLAGS = cr
RANLIB = ranlib

BLAS_INCLUDE_DIR=
BLAS_LIB_DIR=

ifeq ($(KIRBY_USE_BLAS),true)
CFLAGS = -$(COMPILER_OPT_LEVEL) -fPIC -mcpu=hip11 -fPIC -DUSE_BLAS -DKIRBY_ARCH_BISHENG
LDLIBS = $(LIBKIRBY) -L$(BLAS_LIB_DIR) -lkblas --rtlib=compiler-rt
else
CFLAGS = -$(COMPILER_OPT_LEVEL) -fPIC -mcpu=hip11  -fPIC -DKIRBY_ARCH_BISHENG
LDLIBS = $(LIBKIRBY) --rtlib=compiler-rt
endif

LIBKIRBY = $(KIRBY_DIR)/lib/libkirbymm.a
SHAREDLIBKIRBY = $(KIRBY_DIR)/lib/libkirbymm.so

LDFLAGS = -I$(BLAS_INCLUDE_DIR) -L$(BLAS_LIB_DIR) -I$(KIRBY_DIR)/include -I$(KIRBY_DIR)/kernels -I${BLAS_DIR}/include

OS_NAME = $(shell uname -s)
ifeq ($(OS_NAME),Linux)
LDLIBS += -lrt
endif
