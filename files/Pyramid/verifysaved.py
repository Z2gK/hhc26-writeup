import sys, hashlib, hmac

if len(sys.argv) != 2:
    print("Verify binary HHZ save file")
    print("Argument: <filename>")
    exit()

filename = sys.argv[1]
with open(filename, "rb") as fp:
    data = fp.read()

SIGNING_KEY = b"SaNtA-sNoWbAlL-jAcK-fRoSt-2026!"

header = data[:9] 
payload = data[9:-64]
savedhmac = data[-64:]

print("Checking the header...")
if header[:5] == b"HHZ\x01\x01":
    print("Magic values and version found")
payloadlenbytes = len(payload).to_bytes(4, byteorder='little')
print("Payload length =", len(payload))
print("Expected payload length bytes =", payloadlenbytes)
if payloadlenbytes == header[5:]:
    print("Payload length value agrees")
else:
    print("PAYLOAD LENGTH VALUE DOES NOT AGREE")

print("\nChecking the SHA256 HMAC...")
sighex = hmac.new(SIGNING_KEY, payload, hashlib.sha256).hexdigest()
print("Expected SHA256 HMAC =", sighex)
if sighex == savedhmac.decode():
    print("HMAC agrees")
else:
    print("HMAC DOES NOT AGREE")
