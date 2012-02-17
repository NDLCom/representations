XMLSTARLET=xmlstarlet

c-defines.h: devices.xml c-defines.xsl
	$(XMLSTARLET) tr c-defines.xsl $< > $@
