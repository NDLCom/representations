XMLSTARLET=xmlstarlet

.PHONY: clean

c-defines.h: devices.xml c-defines.xsl
	$(XMLSTARLET) tr c-defines.xsl $< > $@

clean:
	rm -f c-defines.h
