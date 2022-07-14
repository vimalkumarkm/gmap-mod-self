MOCK_WRAP += gmap_self_bridge_new \
             gmap_self_bridge_delete \
             gmap_self_bridge_name \
             gmap_self_eth_new \
             gmap_self_eth_delete \
             gmap_self_eth_delete_it \
             gmap_self_eth_bridge \
             gmap_self_eth_set_bridge \
             gmap_self_eth_name \

include ../test_defines.mk

TARGET = run_test
SOURCES += $(wildcard ./*.c)
OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.c=.o))) 

include ../test_targets.mk
