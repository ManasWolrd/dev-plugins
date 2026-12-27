import hashlib
import os
from pathlib import Path
import subprocess
import tarfile
from compression import zstd

VERSION = "23.1.7"
PACKAGES = {
    "X64": ("x86_64", "525654af41500b4ead89a02f1657d23fc1351ffb3950a936155fd19bf77c5322"),
    "ARM64": ("aarch64", "2e4f02678e1c895e9fcc86b2da544fb35b3622d8b2dc46a591b54980ed462d7b"),
}


# Keep the tools used by CMake, Ninja and the ARM64 binary check.
TOOLS = {
    "clang", "clang++", "lld-link", "llvm-ar", "llvm-lib", "llvm-mt",
    "llvm-ranlib", "llvm-rc", "llvm-readobj", "llvm-nm", "llvm-objcopy", "llvm-strip",
}
BINARIES = {f"bin/{tool}.exe" for tool in TOOLS}


def install(archive, destination, digest):
    with archive.open("rb") as source:
        if hashlib.file_digest(source, "sha256").hexdigest() != digest:
            raise ValueError("LLVM archive checksum mismatch")

    # LLVM's release archives use a larger window than the zstd default.
    options = {zstd.DecompressionParameter.window_log_max: 31}
    with zstd.open(archive, options=options) as stream:
        with tarfile.open(fileobj=stream, mode="r|") as package:
            for member in package:
                _, _, path = member.name.partition("/")
                if path in BINARIES or path.startswith("lib/clang/"):
                    package.extract(member.replace(name=path), destination, filter="data")


if __name__ == "__main__":
    arch, digest = PACKAGES[os.environ["RUNNER_ARCH"]]
    temp = Path(os.environ["RUNNER_TEMP"])
    archive = temp / "llvm.tar.zst"
    url = (f"https://github.com/llvm/llvm-project/releases/download/llvmorg-{VERSION}/"
           f"clang%2Bllvm-{VERSION}-{arch}-pc-windows-msvc.tar.zst")
    subprocess.run(["curl.exe", "-fSL", "--retry", "3", url, "-o", archive], check=True)
    install(archive, temp / "llvm", digest)
