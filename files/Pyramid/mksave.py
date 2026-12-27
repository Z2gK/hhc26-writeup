import hmac, zlib, sys, base64, hashlib

SIGNING_KEY = b"SaNtA-sNoWbAlL-jAcK-fRoSt-2026!"

if len(sys.argv) != 2:
    print("Create HHZ save files from JSON file")
    print("Files are saved to out.bin and out.hhz")
    print("Argument: <json filename>")
    exit()

filename = sys.argv[1]
with open(filename, "rb") as fp:
    uncompressed = fp.read()
payload = zlib.compress(uncompressed)

magic = b"HHZ\x01\x01"
header = magic + len(payload).to_bytes(4, byteorder='little')
print("Payload size =", len(payload))
print(len(payload).to_bytes(4, byteorder='little'))

sig = hmac.new(SIGNING_KEY, payload, hashlib.sha256).hexdigest().encode()
data = header + payload + sig
print("HMAC =", sig.decode())

with open("out.bin", "wb") as ofp:
    ofp.write(data)

with open("out.hhz", "w") as ofp:
    ofp.write(base64.b64encode(data).decode())

print("Save files output to out.bin and out.hhz")

    
