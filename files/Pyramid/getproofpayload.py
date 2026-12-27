import base64
import urllib.parse
import sys
import hashlib
import zlib

if len(sys.argv) != 2:
    print("Please provide URL-safe b64 encoded string")
    exit()

s = sys.argv[1]

def decode_url_base64(encoded_str: str) -> bytes:
    # 1. Optional: Decode percent-encoding (e.g., %3D -> =) if present in raw URLs
    #unquoted_str = urllib.parse.unquote(encoded_str)
    
    # 2. Add missing '=' padding so the length is a multiple of 4
    padding = '=' * (-len(encoded_str) % 4)
    padded_str = encoded_str + padding
    
    # 3. Decode using the URL-safe alphabet (- and _ instead of + and /)
    decoded_bytes = base64.urlsafe_b64decode(padded_str)
    
    # 4. Convert bytes back to a UTF-8 string
    # return decoded_bytes.decode('utf-8')
    return decoded_bytes

# Example usage (JWT header)
# sample = "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9"
b = decode_url_base64(s)
print("Number of bytes = ", len(b))
# print(b)
 
decompressed = zlib.decompress(b)
print(decompressed)

# md5hash = hashlib.md5(decompressed).digest()
# print("MD5 =", md5hash)
# sha1hash = hashlib.sha1(decompressed).digest()
# print("SHA1 =", sha1hash)
# sha256hash = hashlib.sha256(decompressed).digest()
# print("SHA256 =", sha256hash)

# Output: {"alg":"HS256","typ":"JWT"}
