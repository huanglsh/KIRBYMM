CC = clang
CXX = clang++

ARCH = ar
ARCHFLAGS = cr
RANLIB = ranlib

ifeq ($(KIRBY_USE_BLAS),true)
CFLAGS = -$(COMPILER_OPT_LEVEL) -framework Accelerate -fPIC -march=armv8-a+sme2+sme -fPIC -DUSE_BLAS -DKIRBY_ARCH_APPLE -g
LDLIBS = $(LIBKIRBY) --rtlib=compiler-rt
else
CFLAGS = -$(COMPILER_OPT_LEVEL) -fPIC -march=native+sme+sme2  -fPIC -DKIRBY_ARCH_APPLE -g
LDLIBS = $(LIBKIRBY)
endif

LIBKIRBY = $(KIRBY_DIR)/lib/libkirbymm.a
SHAREDLIBKIRBY = $(KIRBY_DIR)/lib/libkirbymm.so

LDFLAGS = -I$(BLAS_INCLUDE_DIR) -L$(BLAS_LIB_DIR) -I$(KIRBY_DIR)/include -I$(KIRBY_DIR)/kernels -I${BLAS_DIR}/include

OS_NAME = $(shell uname -s)
ifeq ($(OS_NAME),Linux)
LDLIBS += -lrt
endif

