import sys, os
import zlib

if len(sys.argv) != 2:
    print("Construct firmware header for FrostLink firmware")
    print("Argument: <image filename>")
    exit()

filename = sys.argv[1]
sz = os.path.getsize(filename)
szheader = sz.to_bytes(4, byteorder='little')
print("Size =", sz)
print("Size =", hex(sz))
print("Size =", szheader)

fp = open(filename, "rb")
data = fp.read()
checksum = zlib.crc32(data)
checksumheader = checksum.to_bytes(4, byteorder='little')
print("Checksum =", checksum)
print("Checksum =", hex(checksum))
print("Checksum =", checksumheader)
fp.close()

magic = b'\x46\x52\x53\x54'
padding = b'\x01\x00\x00\x00'

header = magic + szheader + checksumheader + padding
ofp = open("header.bin", "wb")
ofp.write(header)
ofp.close()

print("Constructed header =")
print(header.hex())
print("Header has been output to header.bin")
print("Use the cat command to attach the header to firmware")
