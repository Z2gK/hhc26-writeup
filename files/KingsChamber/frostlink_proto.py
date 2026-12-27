"""FrostLink Protocol (FLNK) codec used by frostlinkd.

Wire format:
    0x00  4   Magic "FLNK"
    0x04  2   Version (LE uint16, currently 1)
    0x06  2   Msg type (LE uint16: 0x01 telemetry, 0x02 command, 0x03 beacon)
    0x08  8   Timestamp (unix epoch, LE uint64)
    0x10  16  IV (random per packet)
    0x20  ..  Ciphertext: AES-256-CBC(key=uplink.key, iv=above) of a JSON
              payload, PKCS#7 padded

The inner JSON always carries a "recipient" field (a client name, or "ALL"
for broadcast); frostlinkd routes on it.
"""
from __future__ import annotations

import json
import os
import struct
from dataclasses import dataclass

from Crypto.Cipher import AES

MAGIC = b"FLNK"
VERSION = 1

MSG_TELEMETRY = 0x01
MSG_COMMAND = 0x02
MSG_BEACON = 0x03

_HEADER = struct.Struct("<4sHHQ16s")  # magic, version, msg_type, timestamp, iv
HEADER_LEN = _HEADER.size  # 32
KEY_LEN = 32  # AES-256
IV_LEN = 16
_BLOCK = 16  # AES block size


class ProtocolError(ValueError):
    """Packet was malformed, truncated, or failed to decrypt."""


def _pad(data: bytes) -> bytes:
    n = _BLOCK - (len(data) % _BLOCK)
    return data + bytes([n]) * n


def _unpad(data: bytes) -> bytes:
    if not data or len(data) % _BLOCK != 0:
        raise ProtocolError("ciphertext not block-aligned")
    n = data[-1]
    if n < 1 or n > _BLOCK or data[-n:] != bytes([n]) * n:
        raise ProtocolError("bad PKCS#7 padding (wrong key?)")
    return data[:-n]


def encode(
    key: bytes,
    msg_type: int,
    payload: dict,
    *,
    timestamp: int,
    iv: bytes | None = None,
) -> bytes:
    """Serialize and encrypt one FLNK packet. `iv` is generated if omitted."""
    if len(key) != KEY_LEN:
        raise ProtocolError(f"key must be {KEY_LEN} bytes, got {len(key)}")
    if iv is None:
        iv = os.urandom(IV_LEN)
    elif len(iv) != IV_LEN:
        raise ProtocolError(f"iv must be {IV_LEN} bytes, got {len(iv)}")

    plaintext = json.dumps(payload, separators=(",", ":")).encode("utf-8")
    enc = AES.new(key, AES.MODE_CBC, iv)
    ciphertext = enc.encrypt(_pad(plaintext))

    header = _HEADER.pack(MAGIC, VERSION, msg_type, timestamp & 0xFFFFFFFFFFFFFFFF, iv)
    return header + ciphertext


@dataclass
class Packet:
    version: int
    msg_type: int
    timestamp: int
    iv: bytes
    payload: dict

    @property
    def recipient(self) -> str:
        return self.payload.get("recipient", "")


def decode(key: bytes, packet: bytes) -> Packet:
    """Parse and decrypt one FLNK packet. Raises ProtocolError on any fault."""
    if len(key) != KEY_LEN:
        raise ProtocolError(f"key must be {KEY_LEN} bytes, got {len(key)}")
    if len(packet) < HEADER_LEN:
        raise ProtocolError(f"packet too short ({len(packet)} < {HEADER_LEN})")

    magic, version, msg_type, timestamp, iv = _HEADER.unpack_from(packet, 0)
    if magic != MAGIC:
        raise ProtocolError(f"bad magic {magic!r} (expected {MAGIC!r})")
    if version != VERSION:
        raise ProtocolError(f"unsupported version {version}")

    ciphertext = packet[HEADER_LEN:]
    if len(ciphertext) == 0 or len(ciphertext) % _BLOCK != 0:
        raise ProtocolError("ciphertext not block-aligned")
    dec = AES.new(key, AES.MODE_CBC, iv)
    try:
        plaintext = _unpad(dec.decrypt(ciphertext))
    except ValueError as e:
        raise ProtocolError(f"decrypt failed: {e}") from e

    try:
        payload = json.loads(plaintext)
    except json.JSONDecodeError as e:
        raise ProtocolError(f"payload is not valid JSON: {e}") from e
    if not isinstance(payload, dict):
        raise ProtocolError("payload JSON is not an object")

    return Packet(version, msg_type, timestamp, iv, payload)


def load_key(path: str) -> bytes:
    """Read a raw 32-byte AES key from disk."""
    with open(path, "rb") as f:
        key = f.read()
    if len(key) != KEY_LEN:
        raise ProtocolError(f"{path}: key is {len(key)} bytes, expected {KEY_LEN}")
    return key
