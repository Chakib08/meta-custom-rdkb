SUMMARY = "Greeting printed once at boot"
DESCRIPTION = "Prints a greeting with the hostname, kernel release and uptime, then reports the running image name"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://hello-claude.c \
           file://hello-claude.sh \
           file://hello-claude.service \
"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_SERVICE:${PN} = "hello-claude.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_compile() {
    ${CC} ${CFLAGS} ${CPPFLAGS} -Wall -Wextra -DHELLO_CLAUDE_VERSION='"${PV}"' \
        ${S}/hello-claude.c -o ${B}/hello-claude ${LDFLAGS}
}

do_install() {
    install -d ${D}${bindir} ${D}${systemd_system_unitdir}
    install -m 0755 ${B}/hello-claude ${D}${bindir}/hello-claude
    install -m 0755 ${S}/hello-claude.sh ${D}${bindir}/hello-claude.sh
    install -m 0644 ${S}/hello-claude.service ${D}${systemd_system_unitdir}/hello-claude.service
}
