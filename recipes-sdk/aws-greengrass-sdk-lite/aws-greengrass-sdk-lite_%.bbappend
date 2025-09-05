FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
SRCREV = "039ec362a2e4541203ce01ed972fe9d308077e79"

PV = "git"

SRC_URI:remove = "file://0001-fix-crc32-syntax.patch"

EXTRA_OECMAKE:append = " -DGGL_LOG_LEVEL=INFO"