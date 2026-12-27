import hashlib
import hmac

secret_key = b"Pr377ySur37hisIsS3cur3"
message = b"9:1425000"

# Calculate the HMAC-SHA256 signature  
signature = hmac.new(secret_key, message, hashlib.sha256).hexdigest()
print(signature) 
