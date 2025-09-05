SUMMARY = "AWS Greengrass IoT Core Receiver Component"
DESCRIPTION = "Component that receives messages via AWS IoT Core"
HOMEPAGE = "https://github.com/aws4embeddedlinux/meta-aws"
LICENSE = "Apache-2.0"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/Apache-2.0;md5=89aea4e17d99a7cacdbeed46a0096b10"

GREENGRASS_VARIANT ?= "lite"
DEPENDS = "aws-greengrass-sdk-lite"

SRC_URI = " \
    file://main.c \
    file://CMakeLists.txt \
    file://component-recipe.yaml \
"

S = "${UNPACKDIR}"
INSANE_SKIP:${PN}-dbg += "buildpaths"

inherit cmake
inherit_defer ${@'greengrass-lite-component' if d.getVar('GREENGRASS_VARIANT') == 'lite' else 'greengrass-component'}

do_install:append() {
    if [ "${GREENGRASS_VARIANT}" = "lite" ]; then
        install -m 0755 ${B}/iot-receiver ${D}${GGL_ARTIFACTS_DIR}/${COMPONENT_NAME}/${COMPONENT_VERSION}/
    fi
}

RDEPENDS:${PN} += "aws-greengrass-sdk-lite bash"
