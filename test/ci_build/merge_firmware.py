# PlatformIO post-build step: merge the bootloader, partition table, boot_app0
# and application into one image flashable at offset 0x0. This is what web
# flashers (https://espressif.github.io/esptool-js/) expect and it lets people
# flash the CI test firmware with a single command and no toolchain.
#
# Produces <PROGNAME>-factory.bin next to firmware.bin in $BUILD_DIR.

# ruff: noqa: F821 - PlatformIO injects Import() and env into SCons scripts
Import("env")

board_config = env.BoardConfig()

chip = board_config.get("build.mcu", "esp32")
flash_size = board_config.get("upload.flash_size", "4MB")
flash_mode = board_config.get("build.flash_mode", env.subst("$BOARD_FLASH_MODE"))
flash_freq = str(board_config.get("build.f_flash", "40000000L"))
flash_freq = flash_freq.replace("000000L", "m").replace("L", "")
# The espressif32 builder exposes the app offset as $ESP32_APP_OFFSET; fall
# back to the board manifest and then the common default.
app_offset = (
    env.subst("$ESP32_APP_OFFSET")
    or board_config.get("upload.offset_address", "")
    or "0x10000"
)


def esptool_command(env):
    """Return the command prefix that runs esptool ($OBJCOPY).

    Older espressif32 platforms ship esptool as a Python script (esptool.py),
    which must be run through $PYTHONEXE. espressif32 >= 8.0.0 ships esptool
    5.x as a native executable instead; feeding that to Python fails with
    "SyntaxError: source code cannot contain null bytes". Only prefix the
    interpreter when the tool is actually a Python script.
    """
    esptool = env.subst("$OBJCOPY")
    is_python_script = esptool.endswith(".py")
    if not is_python_script:
        try:
            with open(esptool, "rb") as f:
                head = f.read(64)
            # A text file with a python shebang is a script; anything else
            # (ELF/Mach-O/PE binary) is executed directly.
            is_python_script = head.startswith(b"#!") and b"python" in head
        except OSError:
            # Can't inspect it (e.g. resolved via PATH): keep the historical
            # behaviour of running it through Python.
            is_python_script = True
    if is_python_script:
        return ['"$PYTHONEXE"', f'"{esptool}"']
    return [f'"{esptool}"']


def merge_bin(source, target, env):
    firmware_path = env.subst("$BUILD_DIR/${PROGNAME}.bin")
    merged_path = env.subst("$BUILD_DIR/${PROGNAME}-factory.bin")

    # FLASH_EXTRA_IMAGES holds (offset, path) pairs for the bootloader,
    # partition table and boot_app0; the app itself goes at app_offset.
    segments = []
    for offset, image in env.get("FLASH_EXTRA_IMAGES", []):
        segments += [offset, image]
    segments += [app_offset, firmware_path]

    cmd = esptool_command(env) + [
        "--chip",
        chip,
        "merge_bin",
        "-o",
        f'"{merged_path}"',
        "--flash_mode",
        flash_mode,
        "--flash_freq",
        flash_freq,
        "--flash_size",
        flash_size,
    ]
    for item in segments:
        cmd.append(item if item.startswith("0x") else f'"{item}"')

    env.Execute(env.VerboseAction(" ".join(cmd), f"Merging {merged_path}"))


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", merge_bin)
