import sys

key_map = {4: 'a', 5: 'b', 6: 'c', 7: 'd', 8: 'e', 9: 'f', 10: 'g', 11: 'h', 12: 'i', 13: 'j', 14: 'k', 15: 'l', 16: 'm', 17: 'n', 18: 'o', 19: 'p', 20: 'q', 21: 'r', 22: 's', 23: 't', 24: 'u', 25: 'v', 26: 'w', 27: 'x', 28: 'y', 29: 'z', 30: '1', 31: '2', 32: '3', 33: '4', 34: '5', 35: '6', 36: '7', 37: '8', 38: '9', 39: '0', 40: '\n', 44: ' ', 45: '-', 46: '=', 47: '[', 48: ']', 49: '\\', 51: ';', 52: '\'', 54: ',', 55: '.', 56: '/' }

key_map[57] = "CAPSLOCK"

if len(sys.argv) != 2:
    print("Keylogger capture text file")
    exit()

filename = sys.argv[1]
pressedkeys = []
with open(filename, "r") as fp:
    for line in fp:
        s = line.strip()
        if s != "0000000000000000":
            print(s)
            try:
                pressedkeys.append(key_map[int(s[4:6],16)])
            except:
                print("unknown code", s[4:6])
                pressedkeys.append("UNK")


print(''.join(pressedkeys))
