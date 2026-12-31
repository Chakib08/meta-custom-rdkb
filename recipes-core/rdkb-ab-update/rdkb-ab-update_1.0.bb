SUMMARY = "A/B image updates over SSH for the Raspberry Pi 4"
DESCRIPTION = "Writes a new image to an unused slot, starts it once with tryboot, and goes back unless it is committed"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://rdkb-ab"

S = "${WORKDIR}"

inherit allarch systemd

SYSTEMD_SERVICE:${PN} = "rdkb-ab-trial.service"

RDEPENDS:${PN} = "util-linux-sfdisk"

do_configure[noexec] = "1"
do_compile[noexec] = "1"

do_install() {
    install -d ${D}${sbindir} ${D}${systemd_system_unitdir}
    install -m 0755 ${S}/rdkb-ab ${D}${sbindir}/rdkb-ab
    sh ${S}/rdkb-ab trial-unit > ${D}${systemd_system_unitdir}/rdkb-ab-trial.service
    chmod 0644 ${D}${systemd_system_unitdir}/rdkb-ab-trial.service
}
