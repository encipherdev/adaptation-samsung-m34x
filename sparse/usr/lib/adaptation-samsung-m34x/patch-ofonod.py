#!/usr/bin/env python3
"""Fix open_channel_cb GSList use-after-free in Droidian ofono 1.29 arm64.

When iccOpenLogicalChannel fails (e.g. MISSING_RESOURCE on ISIM IMPI read),
open_channel_cb iterates the GSList and frees the current node inside the
callback before reading x19->next, causing SIGSEGV. Pre-loading x19->next
before `blr x4` eliminates the crash cleanly.
"""
import os
import shutil
import sys

OFONOD = sys.argv[1] if len(sys.argv) > 1 else "/usr/sbin/ofonod"
OFFSET = 0xC001C
OLD = bytes.fromhex(
    "1f2003d5640240f9e003152a810a40b9848840a980003fd6730640f953ffffb5"
)
NEW = bytes.fromhex(
    "640240f9730640f9e003152a810a40b9848840a980003fd61f2003d533ffffb5"
)

if not os.path.isfile(OFONOD):
    sys.exit(0)

data = bytearray(open(OFONOD, "rb").read())
chunk = bytes(data[OFFSET : OFFSET + len(OLD)])

if chunk == NEW:
    print("ofonod already patched")
    sys.exit(0)
if chunk != OLD:
    print("ofonod signature mismatch (different version?), skipping")
    sys.exit(0)

bak = OFONOD + ".bak"
if not os.path.exists(bak):
    shutil.copy2(OFONOD, bak)

data[OFFSET : OFFSET + len(NEW)] = NEW
tmp = OFONOD + ".tmp"
with open(tmp, "wb") as f:
    f.write(data)
os.chmod(tmp, 0o755)
os.replace(tmp, OFONOD)
print("ofonod UAF patch applied")
