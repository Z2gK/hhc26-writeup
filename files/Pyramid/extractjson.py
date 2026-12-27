import sys, os, zlib

if len(sys.argv) != 2:
    print("Carve out JSON content from HHZ saved-game bin file")
    print("JSON payload is output to save.json")
    print("Argument: <filename>")
    exit()


filename = sys.argv[1]

sz = os.path.getsize(filename)
# print("File size =", sz)

fp = open(filename, "rb")
data = fp.read()
fp.close()
#print(data)

payload = data[9:]
payload = payload[:-64]

#print(payload.hex())

#decompressed = zlib.decompress(payload, wbits=-15)
decompressed = zlib.decompress(payload)
print(decompressed.decode('utf-8'))

with open("save.json", "w") as ofp:
    ofp.write(decompressed.decode('utf-8'))

