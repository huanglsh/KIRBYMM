export KIRBY_DIR=../KMM_LIB

KIRBY_ARCH ?= apple

ifeq ($(KIRBY_ARCH),apple)
include $(KIRBY_DIR)/make.inc.files/make.apple.inc
else ifeq ($(KIRBY_ARCH),bisheng)
include $(KIRBY_DIR)/make.inc.files/make.bisheng.inc
else
$(error Unsupported KIRBY_ARCH='$(KIRBY_ARCH)'. Supported values: apple, bisheng)
endif

KIRBY_TEST_CC_SRC= \
								 test_kmm_sgemm.c \

KIRBY_TEST_CPP_SRC=\


OTHER_DEP = \
		                $(LIBKIRBY) \

#$(info ${OTHER_DEP})

KIRBY_TEST_EXE= $(KIRBY_TEST_CC_SRC:.c=.x) $(KIRBY_TEST_CPP_SRC:.cpp=.x)

all: $(KIRBY_TEST_EXE)

clean:
	rm -f $(KIRBY_TEST_EXE)

# ---------------------------------------------------------------------------
# Executable files compiling rules
# ---------------------------------------------------------------------------
%.x: %.c ${OTHER_DEP}
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

%.x: %.cpp ${OTHER_DEP}
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)
# ---------------------------------------------------------------------------
