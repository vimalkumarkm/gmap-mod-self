all: gmap-mod-self.odl

gmap-mod-self.odl:  %: %.m4
	m4 -P -DCONFIG_SAH_SERVICES_GMAP_SELF_DEVTYPE_WIFIREPEATER=$(CONFIG_SAH_SERVICES_GMAP_SELF_DEVTYPE_WIFIREPEATER) -DSTAGINGDIR=$(STAGINGDIR) $(<) > $(@)

clean:
	rm -f gmap-mod-self.odl

.PHONY: all clean
