<?xml version="1.0"?>

<xsl:stylesheet version="1.0"
xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
<xsl:output method="text" encoding="ascii" />
<xsl:strip-space elements="/" />

<xsl:template match="/">
<xsl:text>#ifndef REPRESENTATIONS_XML_C_DEFINES_H
#define REPRESENTATIONS_XML_C_DEFINES_H

/******************
 * device-classes *
 ******************/</xsl:text>
<xsl:apply-templates select="//deviceclass"/>

/******************
 * devices        *
 ******************/<xsl:apply-templates select="//device"/>

#endif
</xsl:template>

<!-- do not output descriptions -->
<xsl:template match="text()"/>

<xsl:key name="registers-from-deviceclass" match="//deviceclass" use="@name" />

<!-- device elements -->
<xsl:template match="device">
<xsl:text>
/* </xsl:text>
<xsl:value-of select="@name"/>
<xsl:text> */
#define REPRESENTATIONS_ADDRESS_</xsl:text>
<xsl:value-of select="@name"/><xsl:text>     </xsl:text><xsl:value-of select="@id"/>
<xsl:variable name="devicename" select="@name"/>
<xsl:variable name="deviceclass" select="@class"/>
<xsl:for-each select="key('registers-from-deviceclass', @class)/*">
#define REPRESENTATIONS_REGISTER_<xsl:value-of select="$devicename"/>_<xsl:value-of select="@name"/><xsl:text>    </xsl:text> REPRESENTATIONS_REGISTER_<xsl:value-of select="$deviceclass"/>_<xsl:value-of select="@name"/>
</xsl:for-each>
<xsl:apply-templates />
<xsl:text>
</xsl:text>
</xsl:template>

<!-- deviceclass elements -->
<xsl:template match="deviceclass">
<xsl:variable name="classname" select="@name"/>
<xsl:text>
/* </xsl:text>
<xsl:value-of select="@name"/>
<xsl:text> */</xsl:text>
<xsl:for-each select="./*">
#define REPRESENTATIONS_REGISTER_<xsl:value-of select="$classname"/>_<xsl:value-of select="@name"/><xsl:text>     </xsl:text><xsl:value-of select="@id"/>
<xsl:apply-templates/>
</xsl:for-each>
<xsl:text>
</xsl:text>
</xsl:template>


</xsl:stylesheet> 