KIRBY_ARCH ?= apple
KIRBY_DIR ?= $(CURDIR)
COMPILER_OPT_LEVEL ?= O3

ifeq ($(KIRBY_ARCH),apple)
include $(KIRBY_DIR)/make.inc.files/make.apple.inc
else ifeq ($(KIRBY_ARCH),bisheng)
include $(KIRBY_DIR)/make.inc.files/make.bisheng.inc
else
$(error Unsupported KIRBY_ARCH='$(KIRBY_ARCH)'. Supported values: apple, bisheng)
endif

$(info * Using CFLAGS=${CFLAGS})
$(info * Using LDFLAGS=${LDFLAGS})

FRAME_CC_SRC=  \
						 sgemm/kmm_sgemm.c \
						 sgemm/kmm_sgemm_util_common.c \

ifeq ($(KIRBY_ARCH),apple)
FRAME_CC_SRC += sgemm/kmm_sgemm_util_sme_sme2.c
else ifeq ($(KIRBY_ARCH),bisheng)
FRAME_CC_SRC += sgemm/kmm_sgemm_util_sve_sve2_sme.c
endif

FRAME_CPP_SRC= \

KERNEL_SRC :=
ifeq ($(KIRBY_ARCH),apple)
KERNEL_SRC += kernels/kmm_sgemm_asm_2x2_sme_sme2.c
else ifeq ($(KIRBY_ARCH),bisheng)
KERNEL_SRC += kernels/kmm_sgemm_asm_2x2_sme_sme2.c
endif

OTHER_DEP = \
		                 include/kmm_sgemm.h \
		                 include/kmm_sgemm_kernel.h \

KIRBY_OBJ=$(FRAME_CC_SRC:.c=.o) $(FRAME_CPP_SRC:.cpp=.o) $(KERNEL_SRC:.c=.o) $(FRAME_CC_SRC_S:.c=.os) $(KERNEL_SRC_S:.c=.os)

all: $(LIBKIRBY) $(SHAREDLIBKIRBY)

$(LIBKIRBY): $(KIRBY_OBJ)
	$(ARCH) $(ARCHFLAGS) $@ $(KIRBY_OBJ)
	$(RANLIB) $@

$(SHAREDLIBKIRBY): $(KIRBY_OBJ)
	$(CC) $(CFLAGS) -shared -o $@ $(KIRBY_OBJ) $(LDLIBS)

# ---------------------------------------------------------------------------
# Object files compiling rules
# ---------------------------------------------------------------------------
%.o: %.c $(OTHER_DEP)
	$(CC) $(CFLAGS) -c $< -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CFLAGS) -c $< -o $@ $(LDFLAGS)
# ---------------------------------------------------------------------------

clean:
	-rm $(KIRBY_OBJ) $(LIBKIRBY) $(SHAREDLIBKIRBY) sgemm/*~ kernels/*~ kernels/*.o include/*~ *~ make.inc.files/*~