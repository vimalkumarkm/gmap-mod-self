MOCK_WRAP += gmap_self_bridge_new \
             gmap_self_bridge_delete \
             gmap_self_bridge_name \
             
include ../test_defines.mk

TARGET = run_test
SOURCES += $(wildcard ./*.c)
OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.c=.o))) 

include ../test_targets.mk
