import sys, re

if len(sys.argv) != 2:
    print("Extracts fields from web server log")
    print("Argument: <filename>")
    exit()


def urldecode(s):
    # return utf-8 string
    b = b''
    idx = 0
    slen = len(s)
    while idx != slen:
        if s[idx] != '%':
            b = b + s[idx].encode()
            idx = idx + 1
        else:
            b = b + bytes.fromhex(s[idx+1:idx+3])
            idx = idx + 3
    return b.decode()

log_pattern = re.compile(
    r'^(?P<ip>\S+) \S+ \S+ \[(?P<time>[^\]]+)\] '
    r'"(?P<request>(?:[^"\\]|\\.)*)" '
    r'(?P<status>\d{3}) (?P<size>\S+) '
    r'"(?P<referrer>(?:[^"\\]|\\.)*)" '
    r'"(?P<user_agent>(?:[^"\\]|\\.)*)"$'
)


# t = r"GET /(X(A))/:%E2%80%9D,1)%E2%80%A8%23If%20P=0%E2%80%A8End%20Sub%E2%80%A8Shared%20Sub%20New%E2%80%A8Dim%20r=HttpContext.Current.Response%E2%80%A8r.Write(%E2%80%9CNEMESIIS-R%E2%80%9D)%E2%80%A8r.Write(%E2%80%9CCE:%E2%80%9D)%E2%80%A8r.Write(System.Environment.MachineName)%E2%80%A8r.Headers(%E2%80%9CX-NemesIIS%E2%80%9D)=%E2%80%9Cbc8ae619%E2%80%9D%E2%80%A8r.Flush%E2%80%A8r.End%E2%80%A8End%20Sub%E2%80%A8Sub%20R(__ctrl)%E2%80%A8%23Const%20P=1%E2%80%A8%23EndIf%E2%80%A8'/.../.../.../.../.../.../.../.../Windows/WinSxS/x86_netfx4-aspnet_webadmin_b03f5f7f11d50a3a_4.0.15713.0_none_ed855a5f1b45acc8/default.aspx/ssssssssssssssssssssssssssssssssssssssssss/..?\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..\x5C..?x HTTP/1.1"

#d = urldecode(t).replace('\u2028', '\n'))
#print(d)

filename = sys.argv[1]
count = 0
with open(filename, "r") as fp:
    for line in fp:
        match = log_pattern.match(line)
        if match:
            data = match.groupdict()
            # print(count)
            print(data["ip"], data["time"])
            print(urldecode(data["request"]).replace('\u2028', '\n')) # utf-8 newline does not break line
            count = count + 1
        print("===")
