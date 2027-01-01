# meta-custom-rdkb

Custom Yocto layer (kirkstone) for RDK-B on the Raspberry Pi 4.

| Recipe | What it adds |
|---|---|
| `hello-claude` | Example module, not in the image: C program, shell script and systemd service |
| `rdkb-ab-update` | A/B image updates over SSH with automatic fallback |
| `rdk-generic-broadband-image.bbappend` | Installs `rdkb-ab-update` and `libgpiod` in the image |

The layer is fetched by [manifests](https://github.com/Chakib08/manifests) (`custom-rdkb.xml`):

```bash
repo init -u https://github.com/Chakib08/manifests -m custom-rdkb.xml -b main
repo sync --no-clone-bundle --no-tags
MACHINE=raspberrypi4-rdk-broadband source meta-custom-rdkb/setup-environment
bitbake rdk-generic-broadband-image
```
