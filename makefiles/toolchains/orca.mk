# ORCA/C and ORCA/M, run by Golden Gate's iix.
# 1. A source compiles to a .root and a .a file, named by its .o without the
#    suffix. The linker takes that name and reads both files itself.
# 2. The .o holds what a library needs from them, since makelib takes one file
#    per source.

ORCA_INFO = https://goldengate.gitlab.io/

CC_DEFAULT ?= iix compile
AS_DEFAULT ?= iix compile
LD_DEFAULT ?= iix link
AR_DEFAULT ?= iix makelib

include $(MWD)/tc-common.mk

CFLAGS +=
ASFLAGS +=
LDFLAGS +=

DSTRING_OPEN = '"
DSTRING_CLOSE = "'
ifneq ($(GIT_VERSION),)
CFLAGS += -DGIT_VERSION=$(DSTRING_OPEN)$(GIT_VERSION)$(DSTRING_CLOSE)
endif
ifneq ($(FUJINET_LIB_VERSION),)
  CFLAGS += -DFNLIB_VERSION_FULL='"$(FUJINET_LIB_VERSION)"'
endif

define include-dir-flag
  -I$1
endef

# ORCA/M has no include path: copy and mcopy name the file from the top directory
define asm-include-dir-flag
endef

define library-dir-flag
  -L$1
endef

define library-flag
  -l$1
endef

# iix's own -I and +D mean something else; ORCA/C takes these through cc=
orca-cflags = $(patsubst -I%,cc=-i%,$(patsubst -D%,cc=-d%,$(CFLAGS)))

# The linker has no library path either, so find each -l in the -L directories
orca-lib-dirs = $(patsubst -L%,%,$(filter -L%,$(LIBS)))
orca-libs = $(foreach l,$(patsubst -l%,%,$(filter -l%,$(LIBS))), \
  $(or $(firstword $(wildcard $(addsuffix /$l,$(orca-lib-dirs)))),$l))

# ORCA/C does not list the headers a source uses, so depend on all of them
orca-headers = $(wildcard $(addsuffix /*.h,$(patsubst -I%,%,$(filter -I%,$(CFLAGS)))))

# One object per call: given several relative names, makelib truncates the
# library and reports success. It also refuses to replace an object, so start a
# new library each time.
define link-lib
  $(call require,iix,$(ORCA_INFO))
  new=$(OBJ_DIR)/lib.$$$$; \
  for obj in $2; do $(AR) -P $$new +$$obj || exit 1; done; \
  mv $$new $1
endef

# A library out of a zip has lost its file type, which the linker goes by. A
# failed link still writes its output, so link under another name.
define link-bin
  $(call require,iix,$(ORCA_INFO))
  $(foreach l,$(orca-libs),iix chtyp -t lib $l && ) \
  $(LD) -P $(LDFLAGS) $(basename $2) $(orca-libs) keep=$(OBJ_DIR)/linked
  mv $(OBJ_DIR)/linked $1
endef

# The .root of a C source only starts a program, so it stays out of the library
# ORCA/C does not look for a header beside the source unless told to.
define compile
  $(call require,iix,$(ORCA_INFO))
  $(CC) -P -I $2 keep=$(basename $1) $(orca-cflags) cc=-i$(patsubst %/,%,$(dir $2))
  @echo '$1: $(orca-headers)' > $(1:.o=.d)
  cp $(basename $1).a $1
  iix chtyp -t obj $1
endef

# The .root of an assembly source is its first segment, and there is no .a when
# that is the only one, so assemble under another name to tell a new .a from an
# old one. ORCA/M names both in upper case, which the linker can't find on a
# case-sensitive disk.
define assemble
  $(call require,iix,$(ORCA_INFO))
  $(AS) -P $(ASFLAGS) $2 keep=$(basename $1)-new
  @echo '$1: $(wildcard $(dir $2)*.equ)' > $(1:.o=.d)
  cp $(basename $1)-new.ROOT $1
  mv $(basename $1)-new.ROOT $(basename $1).root
  if [ -f $(basename $1)-new.A ]; then \
    cat $(basename $1)-new.A >> $1; \
    mv $(basename $1)-new.A $(basename $1).a; \
  fi
  iix chtyp -t obj $1
endef
