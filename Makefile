MODULE_NAME = testthing
C_CODE = main.c
ASM_CODE =
CLEAN =
ALL_TARGETS =

LDOPTS = $(STAGING)/lib/libcon.a $(STAGING)/lib/libauth.a $(STAGING)/lib/libthing.a
ALL_OBJS = $(STAGING)/lib/libcon.a $(STAGING)/lib/libauth.a $(STAGING)/lib/libthing.a

include $(BUILD_HELPERS)/Makefile.user
