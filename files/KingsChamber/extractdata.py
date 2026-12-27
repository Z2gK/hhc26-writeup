from scapy.all import *
import sys, json, struct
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


def decode(key: bytes, packet: bytes):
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
        print(json.dumps(payload, indent=4))
    except json.JSONDecodeError as e:
        raise ProtocolError(f"payload is not valid JSON: {e}") from e
    if not isinstance(payload, dict):
        raise ProtocolError("payload JSON is not an object")

    # return Packet(version, msg_type, timestamp, iv, payload)


if len(sys.argv) != 3:
    print("Extracts and decrypt FrostLink UDP datagrams")
    print("Argument: <pcap filename> <key filename>")
    exit()

filename = sys.argv[1]
print(filename)

keyfilename = sys.argv[2]
print(keyfilename)

kfp = open(keyfilename, "rb")
key = kfp.read()
kfp.close()

print("Key =")
print(key)

count = 0
with PcapReader(filename) as pcapreader:
    for packet in pcapreader:
        if UDP in packet:
            payload = packet.payload.payload.payload.load
            count += 1
            decode(key, payload)

