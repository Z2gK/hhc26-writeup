# Pyramid
## Santa's Game of Ice
*Difficulty: 3 snowflakes* | *Vulnerability covered: Business logic flaw*
### Game Description
This challenge is a repackaged variation of [John Conway's Game of Life](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life). The square grid is known as an Ice Field in this challenge. Cells are in one of two states: either alive or dead. In this challenge, alive and dead cells are defined as squares with and without ice blocks respectively. The rules are the same. Configurations change over generations. In the standard well-known version, any alive cell with fewer than 2 or more than 3 neighbours survive in the next generation. Otherwise, it dies. Any dead cell with exactly 3 neighbours becomes alive in the next generation, otherwise it stays dead. This rule is known as the B3/S23 rulestring. There is a nice simulator [here](https://playgameoflife.com/). In the rest of this write-up we shall adopt the usual terms in which Conway's Game of Life is typically described and explained in the literature.

This challenge turns this simulation into an actual game with certain objectives. Players have a fixed number of moves. In each move, they can either advance, i.e. let the cells transition into the next generation, or they can edit a cell and then advance (still counted as one move). An edit either makes an alive cell dead or a dead cell alive. In the language of this challenge:

1. Send Frost Pulse = Advance to the next generation (we call such moves "**advance**")
2. Apply Winter Magic Change = Edit exactly one cell and advance to the next generation (we call such moves "**edit-advance**") 

There are 2 rounds. The first is the training round where the player needs to end up with a configuration of all **still lifes** AND have **exactly 4 alive cells within a certain area** (more on this area later) in the playing field. The player has a maximum of 7 moves and out of these, a maximum of 5 edit-advance moves are allowed. [Still lifes](https://en.wikipedia.org/wiki/Still_life_(cellular_automaton)) as defined conventionally are isolated patterns that do not change from one generation to the next. The simplest examples are the 4-cell box and the 6-cell hive.

In the second round, known as the Assignment, the player has a total of 16 moves where a maximum of 5 edit-advance moves are allowed. The objective is to 1) end up with a configuration of **all still lifes** and 2) have **4 particular cells, which were originally all alive at the start, end up all dead**. The player gets Silver or Gold upon completion of the objectives depending on the number of edit-advance moves made: Gold for 3 or fewer, and Silver otherwise. All attempts, whether successful or not, are logged. 

The player is required to score one Silver and one Gold in order to exploit a web application vulnerability to turn the Silver attempt in the records into Gold. Doing so completes the challenge.

### Game Mechanics
In both Training and Assignment rounds, the client sends a POST request to the endpoint `/api/attempts/<game-id>/pulse` to inform it of the player's move. The POST request body for an "advance" move looks like this:

```
{"revision":10}
```

The value increase by 1 for each successive move.

For an "edit-advance" move, the body has this format:

```
{"revision":8,"edit":{"x":4,"y":4,"alive":false}}
```

The values for the `x` and `y` keys are coordinates of the cell where the edit is done. We are able to map out the layout of the coordinates by observing these values. The entire square grid for both Training and Assignment rounds is 13x16 (rows x columns), with (x=0, y=0) at the top-left corner and (x=15, y=12) at the bottom-right.

After the move is submitted, the server responds with a long JSON structure recording the move history, list of coordinates of cells where editing is allowed, list of coordinates of cells that needs to be dead at the end etc. It is easier to map cells out on [a grid in a spreadsheet](files/Pyramid/cells.ods) for the purpose of visualization.

![cells](/files/Pyramid/cells.png)

The cells highlighted YELLOW in the screenshot here represents cells where editing is allowed BOTH in the Training and Assignment rounds. The cells highlighted GREEN are only relevant for the Training round --- there needs to be exactly 4 alive cells in this area at the end of the round. The cells highlighted ORANGE are only relevant for the Assignment round. These cells are alive at the start and need to be dead at the end.

### Training Round
To recap, for the Training round, which allows for a maximum of 7 moves including a maximum of 5 edit-advance moves, the objectives are:
1. All still lifes for the final configuration
2. Have exactly 4 alive cells in the designated area (i.e. cells marked green in the spreadsheet screenshot above)

The author achieved the objectives by trying manually without the help of solver scripts. This sequence of moves produces the final winning configuration in the screenshot below.

1. Advance
2. Edit-advance at cell (7,8) to turn an alive cell dead
3. Edit-advance at cell (7,8) to turn an alive cell dead
4. Advance
5. Edit-advance at cell (3,4) to turn a dead cell alive
6. Advance
7. Edit-advance at cell (4,4) to turn a dead cell alive

![Training done](/files/Pyramid/trainingdone.png)

The player can proceed to the Assignment once the Training round is completed.

### Assignment Round
For the Assignment round, which allows for a maximum of 16 moves including a maximum of 5 edit-advance moves, the objectives are:
1. End up with a configuration of all still lifes 
2. Have 4 particular cells, which were originally all alive at the start, end up all dead (these are cells highlighted orange in the spreadsheet screenshot above)

This is much harder than the Training round's objectives and the author found it impossible to manually try various possibilities. Thankfully, AI is here to help! After much prompting of various different AI chatbots, Python scripts that solve for [Silver](files/Pyramid/chatgptsol2.py) and [Gold](files/Pyramid/chatgptgoldsol.py) solutions in realistic timings were developed.

These are the moves for Silver award:
1. Edit-advance at cell (5, 6) to turn a dead cell alive
2. Edit-advance at cell (4, 4) to turn an alive cell dead
3. Edit-advance at cell (3, 7) to turn an alive cell dead
4. Advance
5. Advance
6. Edit-advance at cell (7, 7) to turn a dead cell alive
7. Advance
8. Advance
9. Edit-advance at cell (7, 7) to turn a dead cell alive
10. Advance for all the remaining moves
11. ... 

These are moves for Gold award:
1. Edit-advance at cell (7, 4) to turn a dead cell alive
2. Edit-advance at cell (5, 7) to turn a dead cell alive
3. Edit-advance at cell (3, 8) to turn a dead cell alive
4. Advance for all the remaining moves
5. ...

![Silver completed](files/Pyramid/clearentrancedone.png)

![Gold completed](files/Pyramid/clearentrancegolddone.png)

### Turning a Silver attempt into Gold
Once we have Silver and Gold attempts in our pocket, we can get the server to recheck the records in the logbook. Every time we click on the Recheck Official Record button in the logbook for an attempt, the client sends a POST request to the endpoint `/api/attempts/<game-id>/qualify` with a body of this form:

```
{"revision":16}
```

The server then responds with a payload of this form:

```
{"attempt_id":"<game-id>","expires_at":1796654278,"grade":"Gold","proof":".eJxdj11uwyAQhO_Cs5Fsg8HOBXoMxM-SUGFjLdhKFOXuBfmhVV9nvp2deZM96hegCo7ciHTcGz32XGvGBcjZSD3xXjAumRCjIx3ROYf7tsJWKm8jaKTlAbSkV36knVYd9Wahkj48y4GgTsAc0lbx_xD1AaKj51BpPCJkaKE-bKEANYzmkV1mMt9gSzhBpaPYtAK5vf80Ub_-2iIKHtD-13BVM0sEd4mfjtxRu3pOvlJsc_YD95SbkLwPNuhIEWxCRy-wI1tqc26E254x7ixIvvBZjoZZt8AwDWCFn6ypKDz3gJCVrh0GuQgx8VHOnx81GXdS.m2RkfVHJ9446HvdkPyeHjFuUlV8","qualification_id":"bc340b63864b4b33bd49d3cf8aa3ec66"}
```

The client then sends a POST request to the endpoint `/api/attempts/<game-id>/official-record` with this body:

```
{"revision":16,"proof":".eJxdj1FuwyAQRO_Ct5FsgyHOBXoMtMCSUBGwAFuJoty9IH-06u_M29mZN9kCvDArb8mVSMudhnnkAIwLlBctYeGjYFwyIWZLBgKl-Ft8YKyNNwEh03pHWtOr3NNGm54hGmyk88-6Z1QH5uJTbPh_iDqPwdJjanTeAxbsoc5HX5FqRsvMTjPpbzTVH6jSXk16ILm-_zRRv_6jR9S8Y__fwlXLrAHtKX4Gcstg2zn5SqHP2fa8pdKF5Jw3HgLNaFK29AQHElOf07ZqsCtbLhymka_aaLeuji0zn8ZJAoOG4nPzGYuC1mGSqxALY-Py-QE3J3cK.ngDEENpq7xINzShIs1fwv-GCado"}
```

If there is no problem, server responds with a long JSON structure describing details of the attempt, including the string `No Official Record contradiction demonstrated` for the `workshop_integrity_status` key.

```
...
"workshop_integrity_status":"No Official Record contradiction demonstrated" 
...
```

We notice that the client sends back the same `proof` value sent by the server. It looks base-64 encoded with a dot `.` right at the start. This actually is zlib compressed data encoded in base-64. We decoded a sample with the help of a short [script](files/Pyramid/getproofpayload.py) and uncompressed it:

```
$ python getproofpayload.py "eJxdj1FuwyAQRO_Ct5FsgyHOBXoMtMCSUBGwAFuJoty9IH-06u_M29mZN9kCvDArb8mVSMudhnnkAIwLlBctYeGjYFwyIWZLBgKl-Ft8YKyNNwEh03pHWtOr3NNGm54hGmyk88-6Z1QH5uJTbPh_iDqPwdJjanTeAxbsoc5HX5FqRsvMTjPpbzTVH6jSXk16ILm-_zRRv_6jR9S8Y__fwlXLrAHtKX4Gcstg2zn5SqHP2fa8pdKF5Jw3HgLNaFK29AQHElOf07ZqsCtbLhymka_aaLeuji0zn8ZJAoOG4nPzGYuC1mGSqxALY-Py-QE3J3cK"
Number of bytes =  243
b'{"player_id":"7d4fba204aa346e78b7a54063473662d","assignment":"clear-the-toyshop-entrance","fixture_version":"toyshop-entrance-field-v1","ruleset":"finite-b3-s23-v1","objective_outcome":{"assignment_objective_met":true,"field_settled":true},"grade":"Gold","purpose":"official-record-grade","nonce":"cbad93584a1049bcbf99f35241017a3a","expires_at":1796653305}'
```

We note that there is an expiry time, so this proof is not valid forever. There is another dot `.` in the proof string, which delimits the compressed string from what could be a signature. Unfortunately, we could not find the signing key anywhere, so tampering with the content and forging the signature is not an option for us.

In summary this is the flow for the recheck process:
1. Client requests a recheck via `/.../qualify`
2. Server responds with proof
3. Client sends server the same proof via `/.../official-record`
4. Server responds with status of recheck

What if we perform some sort of **replay attack**? Some web apps trust data as long as it is signed and do not check for anything else.

#### Replay Attack 1: Client sends server a Gold proof from previous recent recheck \[UNSUCCESSFUL\]
Our first idea here is for the client to request for a recheck for a Gold attempt in order to get a Gold proof string first, then send over this proof string when requesting for a recheck for a Silver attempt. The use of an intercepting proxy such as Burp is needed here. This is the flow:

1. Client requests a recheck for a Silver attempt via `/.../qualify`
2. Server responds with Silver proof
3. Client sends server a Gold proof obtained earlier via `/.../official-record`
4. ...

Unfortunately the server informs us that the proof has been used.

```
 {"error":"proof_consumed","message":"That grade proof has already been used."}
```

What if we sent the server a proof it has not generated before? Maybe from a previous session?
#### Replay Attack 2: Client sends server a Gold proof from a previous session \[UNSUCCESSFUL\]
This is similar to the previous attack except that we collect a proof from a previous session where a different game instance was spun up. This is our process:

1. Client requests a recheck for a Silver attempt via `/.../qualify`
2. Server responds with Silver proof
3. Client sends server a Gold proof obtained from a different instance via `/.../official-record`
4. ...

The server complains that the proof has expired. So the server checks the timestamp!

```
{"error":"invalid_proof","message":"Grade proof has expired."}
```

There is the idea that the server "consumes the proof" which is likely to be done after the client sends back the proof in step 3. What if we feed it an UNCONSUMED proof?

#### Replay Attack 3: Client sends server an unconsumed Gold proof
We need to harvest the Gold proof first in this way:
1. Client requests a recheck for a **Gold** attempt via `/.../qualify`
2. Server responds with a Gold proof
3. Client (or rather, we the attacker) retains this Gold proof but does not send it back to the Server

Then we request a recheck for a Silver attempt:
1. Client requests a recheck for a Silver attempt via `/.../qualify`
2. Server responds with Silver proof
3. Client sends server the Gold proof just harvested via `/.../official-record`
4. ...

Now this works! The server believes us and turns the Silver attempt into a Gold one!
This completes the challenge.

![Completion](files/Pyramid/GameOfIceCompletion.png)


## Holiday Hack Z: Freezer Dream Tournament
*Difficulty: 3 snowflakes*
*Vulnerabilities covered: Insufficient file integrity verification, signing key exposure, weak encryption*

Holiday Hack Z is a turn-based combat game that pits the player against a variety of HHC characters such as Santa, Frostborg, Alabaster and Jack Frost. The human player can choose to play against either another human player (PvP) or game character (tournament or arcade mode). In addition to the standard set of game actions, each player, depending on the character they take on, have their own special abilities. 

![Main screen](files/Pyramid/hhzmain.png)

If this is our very first match, we have the option of first going through a tutorial match when we play tournament or arcade. The tutorial can be skipped and in that case, we go directly into combat with our opponents. At the start, only the characters of Alabaster and Santa are unlocked for us. If we play in tournament, we face off with Luigi right at the start. In arcade, our opponent could be Santa or Alabaster.

At launch, this game downloads a number of .pck files. These files are also listed in  HHZ-Tournament.resource-packs.json --- this another file requested from the server. Their filenames are of the form HHZ-Tournament.\*.pck. In addition, there is one named statemanagers.pck which will be important later on --- there is a reference to this file in the main HTML source of the main page. In any case, the downloaded files and their filenames can all be observed in an interception proxy.

Such files are archives that bundle resources for web applications (in this case a game) usually written using the Godot game engine (see the lower right of the screenshot above), and may contain source code, images or audio.

There is also a save game function on the main page. This shall be the starting point of our quest. Clicking on the Save Game button saves the game state to save.hhz. This file is base-64 encoded and looks like this in hex after decoding:

```
$ cat save.hhz | base64 -d | hexdump -C
00000000  48 48 5a 01 01 fb 01 00  00 78 9c 7d 52 cb 6e db  |HHZ......x.}R.n.|
00000010  30 10 fc 17 9e a3 c2 71  65 5b f6 ad 68 80 1c da  |0......qe[..h...|
00000020  5e fa c8 a5 28 88 d5 72  65 31 96 48 95 4b da 11  |^...(..re1.H.K..|
00000030  82 fc 7b 57 b6 63 cb 46  93 9b b0 33 9a 9d 9d e1  |..{W.c.F...3....|
00000040  b3 82 80 60 48 a3 77 d1  ba 44 ba 23 67 ac 5b ab  |...`H.w..D.#g.[.|
00000050  55 05 0d d3 cd 2b 4e 4d  a5 4b ef 12 6b c0 68 b7  |U....+NM.K..k.h.|
00000060  f4 36 4e 0e ca 86 cc 35  21 06 4b ac 03 b5 60 dd  |.6N....5!.K...`.|
00000070  5e ff a3 40 1c 83 d7 9c  ba ce 87 a8 5b 08 1b 56  |^..@........[..V|
00000080  ab df 7f ae 81 bf 09 4c  00 17 d5 6a 72 a3 10 38  |.......L...jr..8|
00000090  41 a3 1f 01 37 27 42 ac  03 71 ed 1b c3 6f 53 52  |A...7'B..q...oSR|
000000a0  70 17 eb 85 47 4f 1d 38  43 46 47 2f 28 b4 34 ac  |p...GO.8CFG/(.4.|
000000b0  38 ba ae ac 13 09 72 d4  f6 da 9a a3 ad f1 90 23  |8.....r........#|
000000c0  44 ba 98 ef f7 89 46 e8  2f 1d 8f 50 eb 86 bb ae  |D.....F./..P....|
000000d0  23 1e 11 bc 60 02 e9 ca  07 24 49 64 6d 51 43 15  |#...`....$IdmQC.|
000000e0  29 e8 d6 32 bf f7 87 1c  2a 2c 88 91 da 2e 8e e2  |)..2....*,......|
000000f0  1f 51 bb 1a 98 ae fb 1b  e3 0d f4 a2 21 97 49 60  |.Q..........!.I`|
00000100  fb fb d4 ea f9 65 a0 04  1e ea 89 58 eb 36 b1 58  |.....e.....X.6.X|
00000110  da 33 cf 3b 2c eb 83 4c  65 d7 f5 39 c3 46 6a d4  |.3.;,..Le..9.Fj.|
00000120  dd 96 74 29 b6 1a d2 3b  ef 4e d8 71 17 d6 10 c4  |..t)...;.N.q....|
00000130  90 7c 59 91 53 ea 3f c0  c8 c8 a0 e5 a5 4f 27 29  |.|Y.S.?......O')|
00000140  9f 5b b9 9c 4a a1 4f fb  d8 2f c6 e3 b6 06 60 67  |.[..J.O../....`g|
00000150  dd e1 ad 84 e4 8e 97 d5  96 a3 0f fd 81 c3 30 fc  |..............0.|
00000160  bd 73 b2 3f fa 0d 89 6f  b5 bd fd 10 be 3c f8 c9  |.s.?...o.....<..|
00000170  af af 9f f9 e7 e2 ae bf  ff 4e a9 a1 e5 7d fd 10  |.........N...}..|
00000180  b6 ed ae 8b 9f fa e9 37  fc d1 f5 81 d9 3c 16 ea  |.......7.....<..|
00000190  a0 61 f4 5a de 95 6e bd  91 13 94 bc b0 24 40 f4  |.a.Z..n......$@.|
000001a0  51 b2 3a 59 88 49 f6 5a  99 1c 7c 18 71 7c 8a e9  |Q.:Y.I.Z..|.q|..|
000001b0  84 31 d1 39 bc e4 1a 8f  1b 11 3f a7 b4 a1 7e 38  |.1.9......?...~8|
000001c0  4f e5 b8 ac 96 34 2f 32  cc cb 59 96 53 41 59 81  |O....4/2..Y.SAY.|
000001d0  73 ca 08 67 65 59 18 cc  27 a6 12 0b d3 dc 2c a1  |s..geY..'.....,.|
000001e0  40 c8 16 e5 5c 68 98 9b  0c 16 88 59 39 9d 98 62  |@...\h.....Y9..b|
000001f0  b6 a8 72 9a a2 92 1c b6  14 d8 0e b5 dd be fc 03  |..r.............|
00000200  11 2a 87 1a 36 32 37 31  34 31 66 32 38 30 66 63  |.*..627141f280fc|
00000210  31 30 61 31 64 38 63 38  38 36 30 32 33 33 32 31  |10a1d8c886023321|
00000220  32 62 65 35 64 36 37 35  38 37 39 61 34 66 34 34  |2be5d675879a4f44|
00000230  38 35 33 38 33 66 66 64  61 30 34 30 65 34 66 31  |85383ffda040e4f1|
00000240  64 33 61 35                                       |d3a5|
00000244
```

The hex dump here is for a save file where no game has been won or lost. The first 3 bytes are what look like magic numbers `HHZ` for the file header and the last 64 bytes look like a file signature. It should be noted that save files from the same game states but from different sessions are not identical. Also, loading an un-tampered save file from a previous session generates an error response from the `/api/save/import` endpoint, which receives the content of the loaded save file.

```
{"error":"This Challenge save belongs to a different installation.","error_code":"save_owner_mismatch","ok":false}
```

What information does the file carry and how is it generated?

### File format
The answer lies in [statemanagers.pck](files/Pyramid/statemanagers.pck).

The .pck files can be unpacked and decompiled in a tool such as [GDRE](https://github.com/GDRETools/gdsdecomp/releases). There is even an [online tool](https://www.decompiler.com/godot) that does the same which we did not try. Unfortunately most of the .pck files are not extractable as they are encrypted. The encryption key is probably there somewhere, but we did not spend too much time looking for it. Luckily the most important file is unencrypted.

We managed to extract the source file [save_file_manager.gd](files/Pyramid/save_file_manager.gd) from [statemanagers.pck](files/Pyramid/statemanagers.pck). and found the information required in the following lines:

```
...
## Binary save format (base64 text on disk):
##   Header: HHZ\x01 (magic) + 1-byte schema version + 4-byte LE payload length
##   Payload: zlib-compressed JSON
##   Trailer: 64-byte hex HMAC-SHA256 signature over payload bytes
var _SAVE_MAGIC := PackedByteArray([0x48, 0x48, 0x5A, 0x01])  # HHZ\x01
const _HEADER_SIZE := 9   # 4 magic + 1 version + 4 length
const _SIG_SIZE := 64     # hex-encoded HMAC-SHA256
...
...
const _SIGNING_KEY := "SaNtA-sNoWbAlL-jAcK-fRoSt-2026!"
...
```

The first 3 bytes of the decoded save file are `HHZ`, followed by `0x01` and another one byte for the version. The next 4 bytes are for the payload length in little endian. Hence the header is 9 bytes in length. Most of the rest of the binary is zlib-compressed. The last 64 bytes is the HMAC SHA256 signature in hex over the payload bytes with signing key `SaNtA-sNoWbAlL-jAcK-fRoSt-2026!` defined further down in the source file.

This is consistent with what we observe in our save file sample [save.hhz](file/Pyramid/save.hhz). The first 5 bytes are constant `48 48 5a 01 01`. The next 4 bytes are `fb 01 00 00`, representing the value `0x000001fb` in hex when interpreted in little endian, or 507 in decimal. The length of the binary payload that follows is indeed 507 bytes. Finally the HMAC-SHA256 is calculated over the payload. We wrote the script [verifysaved.py](files/Pyramid/verifysaved.py) to verify this.

```
$ cat save.hhz | base64 -d > save.bin
$ python verifysaved.py save.bin
Checking the header...
Magic values and version found
Payload length = 507
Expected payload length bytes = b'\xfb\x01\x00\x00'
Payload length value agrees

Checking the SHA256 HMAC...
Expected SHA256 HMAC = 627141f280fc10a1d8c8860233212be5d675879a4f4485383ffda040e4f1d3a5
HMAC agrees
```

Knowing how the file signature is computed allows us to also *tamper* with the content and present it to the game application as a legitimate save file. We are almost ready to do that, but we need to inspect the JSON structure of the save file first. It can be extracted by simply uncompressing the payload.

### Save file JSON
We have another script [extractjson.py](files/Pyramid/extractjson.py) to extract and print the JSON structure from the binary file. Here it is in beautified form for our sample save file.

```
$ python extractjson.py save.bin | jq
{
  "arcade_continue_pending": false,
  "arcade_elf_bonus_active": false,
  "arcade_elf_bonus_enabled": false,
  "arcade_tries_remaining": 3,
  "astro_support_marks": [],
  "astro_support_quadrant": 0,
  "casual_jack_support_thresholds": 0,
  "casual_jack_support_turns_remaining": 0,
  "expanded_tournament": false,
  "final_enemy_ids": [],
  "final_enemy_states": [],
  "final_jack_entry_quadrant": 0,
  "final_jack_intro_pending": false,
  "final_jack_opening_force_magic_after_miss": false,
  "final_jack_opening_super_attempted": false,
  "final_jack_phase_active": false,
  "final_jack_player_start_state": {},
  "first_match_music_played": false,
  "is_final_fight": false,
  "last_pve_battle_won": false,
  "player_character_id": "",
  "player_character_state": {},
  "pve_opponent_ids": [],
  "pve_opponent_index": 0,
  "pve_opponent_states": [],
  "pve_wins": 0,
  "run_match_history": [],
  "save_owner_token": "v1.rKVo0ULCsT7DyGReule9GhVrvmwptAy2McSpyrssdj8",
  "saved_game_mode": "menu",
  "total_wins": 0,
  "tutorial_match_done": false,
  "tutorial_seen": false,
  "unlocked_character_keys": [
    "4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df",
    "24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c"
  ],
  "version": 1
}
```

Note that the value of key `"save_owner_token"` changes with session, so if we shut the game window and restart, we will have a different value for this key in the save file. The other fields remain the same. This is probably why a save file from a previous session cannot be loaded. However, this also means that we *might* be able to use that older save file if we just replace the value of `"save_owner_token"` with the one for the current session, hence allowing us to persist our game state indefinitely.

Looking at the JSON structure here, there may be a few things we can do to get us closer to victory, and these are just guesses. We could flip the values of keys `"is_final_fight"` and  `"last_pve_battle_won"`. Maybe change the integers for `"pve_wins"` and `"total_wins"` too? To skip the tutorials, we can also flip `"tutorial_match_done"` and `"tutorial_seen"`. Perhaps more keys can be added to `"unlocked_character_keys"` so we get to play other characters. We need more information at this point to understand how gameplay changes the save file, and how the save file affects gameplay. We need to roll up our sleeves and get into fights!

Here is the content of [another save file](files/Pyramid/save6.hhz) (decoded and uncompressed) generated AFTER winning a number of fight(s) (could be one, two or three?) in arcade or tournament mode (probably tournament). Lots of information has been added. The value for `"player_character_id"` has been changed to `"alabastersnowball"` which refers to the character played by us in the last match. And then there is `"player_character_state"` which has been updated with a huge structure describing the state of our character. There is also `"pve_opponent_states"` which contains the record for the *three* recent opponents Luigi, Frosty Borg and Alabaster. The values for `"pve_wins"` and `"total_wins"` remain at 0. We also have not unlocked any new characters, as we see in `"unlocked_character_keys"`.

```
{
  "arcade_continue_pending": false,
  "arcade_elf_bonus_active": false,
  "arcade_elf_bonus_enabled": false,
  "arcade_tries_remaining": 3,
  "astro_support_marks": [],
  "astro_support_quadrant": 0,
  "casual_jack_support_thresholds": 0,
  "casual_jack_support_turns_remaining": 0,
  "expanded_tournament": false,
  "final_enemy_ids": [],
  "final_enemy_states": [],
  "final_jack_entry_quadrant": 0,
  "final_jack_intro_pending": false,
  "final_jack_opening_force_magic_after_miss": false,
  "final_jack_opening_super_attempted": false,
  "final_jack_phase_active": false,
  "final_jack_player_start_state": {},
  "first_match_music_played": true,
  "is_final_fight": false,
  "last_pve_battle_won": false,
  "player_character_id": "alabastersnowball",
  "player_character_state": {
    "alabaster_cycle_reset_pending_ui": true,
    "alabaster_used_core_actions": {},
    "arcade_use_random_ai_profile": false,
    "astro_mark_hit_streak": 0,
    "astro_mark_retreat_turns_remaining": 0,
    "astro_reposition_pending_mark_quadrant": 0,
    "can_use_super": true,
    "current_quadrant": 3,
    "defend_turns_remaining": 0,
    "energy": 0,
    "health": 0,
    "icecracker_collision_melee_bonus_turns_remaining": 0,
    "id": "alabastersnowball",
    "is_frozen": false,
    "max_energy": 100,
    "max_health": 100,
    "name": "Alabaster Snowball",
    "packed_snow_quadrant": 0,
    "pending_powerup": "",
    "powerup_health_debuff_armed": false,
    "powerup_health_debuff_pending": false,
    "powerup_invuln": false,
    "powerup_invuln_penalty": false,
    "powerup_invuln_penalty_armed": false,
    "powerup_invuln_penalty_trigger_pending": false,
    "powerup_next_charge_reduction": 0,
    "powerup_next_charge_reduction_armed": 0,
    "powerup_overdrive": false,
    "powerup_overdrive_vulnerability": false,
    "powerup_overdrive_vulnerability_armed": false,
    "powerup_overdrive_vulnerability_trigger_pending": false,
    "powerup_super_recharged": true,
    "recent_astro_retask_hits": [],
    "recent_astro_retasks": [],
    "recent_incoming_attacks": [
      {},
      {},
      {},
      {}
    ],
    "recent_move_quadrants": [
      1,
      4,
      4,
      3
    ],
    "super_buff_active": false,
    "super_laser_armed_next_turn": false,
    "super_laser_mark_turns": {},
    "super_laser_marks": [],
    "super_laser_turns_remaining": 0
  },
  "pve_opponent_ids": [
    "luigi",
    "frostyborg",
    "icecracker"
  ],
  "pve_opponent_index": 0,
  "pve_opponent_states": [
    {
      "alabaster_cycle_reset_pending_ui": false,
      "alabaster_used_core_actions": {},
      "arcade_use_random_ai_profile": false,
      "astro_mark_hit_streak": 0,
      "astro_mark_retreat_turns_remaining": 0,
      "astro_reposition_pending_mark_quadrant": 0,
      "can_use_super": true,
      "current_quadrant": 2,
      "defend_turns_remaining": 0,
      "energy": 60,
      "health": 2,
      "icecracker_collision_melee_bonus_turns_remaining": 0,
      "id": "luigi",
      "is_frozen": false,
      "max_energy": 100,
      "max_health": 100,
      "name": "Luigi",
      "packed_snow_quadrant": 0,
      "pending_powerup": "",
      "powerup_health_debuff_armed": false,
      "powerup_health_debuff_pending": false,
      "powerup_invuln": false,
      "powerup_invuln_penalty": false,
      "powerup_invuln_penalty_armed": false,
      "powerup_invuln_penalty_trigger_pending": false,
      "powerup_next_charge_reduction": 10,
      "powerup_next_charge_reduction_armed": 0,
      "powerup_overdrive": false,
      "powerup_overdrive_vulnerability": false,
      "powerup_overdrive_vulnerability_armed": false,
      "powerup_overdrive_vulnerability_trigger_pending": false,
      "powerup_super_recharged": true,
      "recent_astro_retask_hits": [],
      "recent_astro_retasks": [],
      "recent_incoming_attacks": [
        {},
        {},
        {},
        {}
      ],
      "recent_move_quadrants": [
        2,
        3,
        2,
        3
      ],
      "super_buff_active": false,
      "super_laser_armed_next_turn": false,
      "super_laser_mark_turns": {},
      "super_laser_marks": [],
      "super_laser_turns_remaining": 0
    },
    {
      "alabaster_cycle_reset_pending_ui": false,
      "alabaster_used_core_actions": {},
      "arcade_use_random_ai_profile": false,
      "astro_mark_hit_streak": 0,
      "astro_mark_retreat_turns_remaining": 0,
      "astro_reposition_pending_mark_quadrant": 0,
      "can_use_super": true,
      "current_quadrant": 1,
      "defend_turns_remaining": 0,
      "energy": 20,
      "health": 100,
      "icecracker_collision_melee_bonus_turns_remaining": 0,
      "id": "frostyborg",
      "is_frozen": false,
      "max_energy": 100,
      "max_health": 100,
      "name": "Fr0sty8org",
      "packed_snow_quadrant": 0,
      "pending_powerup": "",
      "powerup_health_debuff_armed": false,
      "powerup_health_debuff_pending": false,
      "powerup_invuln": false,
      "powerup_invuln_penalty": false,
      "powerup_invuln_penalty_armed": false,
      "powerup_invuln_penalty_trigger_pending": false,
      "powerup_next_charge_reduction": 0,
      "powerup_next_charge_reduction_armed": 0,
      "powerup_overdrive": false,
      "powerup_overdrive_vulnerability": false,
      "powerup_overdrive_vulnerability_armed": false,
      "powerup_overdrive_vulnerability_trigger_pending": false,
      "powerup_super_recharged": false,
      "recent_astro_retask_hits": [],
      "recent_astro_retasks": [],
      "recent_incoming_attacks": [],
      "recent_move_quadrants": [],
      "super_buff_active": false,
      "super_laser_armed_next_turn": false,
      "super_laser_mark_turns": {},
      "super_laser_marks": [],
      "super_laser_turns_remaining": 0
    },
    {
      "alabaster_cycle_reset_pending_ui": false,
      "alabaster_used_core_actions": {},
      "arcade_use_random_ai_profile": false,
      "astro_mark_hit_streak": 0,
      "astro_mark_retreat_turns_remaining": 0,
      "astro_reposition_pending_mark_quadrant": 0,
      "can_use_super": true,
      "current_quadrant": 1,
      "defend_turns_remaining": 0,
      "energy": 20,
      "health": 100,
      "icecracker_collision_melee_bonus_turns_remaining": 0,
      "id": "icecracker",
      "is_frozen": false,
      "max_energy": 100,
      "max_health": 100,
      "name": "Icecracker",
      "packed_snow_quadrant": 0,
      "pending_powerup": "",
      "powerup_health_debuff_armed": false,
      "powerup_health_debuff_pending": false,
      "powerup_invuln": false,
      "powerup_invuln_penalty": false,
      "powerup_invuln_penalty_armed": false,
      "powerup_invuln_penalty_trigger_pending": false,
      "powerup_next_charge_reduction": 0,
      "powerup_next_charge_reduction_armed": 0,
      "powerup_overdrive": false,
      "powerup_overdrive_vulnerability": false,
      "powerup_overdrive_vulnerability_armed": false,
      "powerup_overdrive_vulnerability_trigger_pending": false,
      "powerup_super_recharged": false,
      "recent_astro_retask_hits": [],
      "recent_astro_retasks": [],
      "recent_incoming_attacks": [],
      "recent_move_quadrants": [],
      "super_buff_active": false,
      "super_laser_armed_next_turn": false,
      "super_laser_mark_turns": {},
      "super_laser_marks": [],
      "super_laser_turns_remaining": 0
    }
  ],
  "pve_wins": 0,
  "run_match_history": [],
  "save_owner_token": "v1.lSe-ymUaWj1__sjPGew23nHteVaIkAmQf5bd7GiDviI",
  "saved_game_mode": "pve",
  "total_wins": 0,
  "tutorial_match_done": true,
  "tutorial_seen": false,
  "unlocked_character_keys": [
    "4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df",
    "24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c"
  ],
  "version": 1
}

```

We still need to dig deeper.

### Game Character Keys
One crucial piece of information comes from the WebSocket request to `hhz.2026.holidayhackchallenge.com/ws` at the launch of the game. These are the request and response:

```
{"type":"request_keypack"} 
```

```
{"type": "cache_sync", "mask": 189, "payload": "xp/c0dzf3M7J2M/O09LK39zR0Z+Hn4nehNuE2IuFkN6J34iQidiF2JCF3ovYkNjeiN/fhdneiY3Z25+Rn87c08ncn4efj4nZhNyF3tyQit+LiJCJ3onZkNyK3t6Q34+N2YWIituJ2I/en5Gf28/SzsnE39LP2p+Hn4re2IuO29mJkIre2d+QiYqI3JDc2InYkIWFjNjb3ITcioyNjZ+Rn9HI1NrUn4ef2IjcjIrbioyQiN+KipCJ2d6FkITbiduQ3onfj4SNiY3ejozen5Gf19ze1tvP0s7Jn4efj4mE2YXfj4SQjISLjZCJj9vfkN+OiIqQjYSK2YXf29+Fj9mJn5Gf3M7Jz9LJz9LR0Z+Hn9+M2I6N34SMkI6L2diQiduN3JDfjtvfkIXf24mEi4TciYjbi5+Rn9Te2N7P3N7W2M+fh5/bjIuJ3IyI2ZDbidjfkInZj4uQhdyNiZDbhI/e29iO3NuJ2YmfkZ/Y0dufh5+L24nZj9jYhZCF2d+KkInbhYSQ39jbjZCK2NyFhN6LjoSL3tmfwA=="}
```

This request is only made ONCE per session, so we only observe this again we re-launch the game after we had shutdown the game window. The base-64 encoded payload does not decode to readable text, but if we view it in hex, we observe that there is not a lot of entropy, i.e. certain byte values appear with high frequencies. The value for `"mask"` is different each time, and so is the payload. Looks fishy.

```
$ echo -n "xp/c0dzf3M7J2M/O0....NyFhN6LjoSL3tmfwA==" | base64 -d | hexdump -C
00000000  c6 9f dc d1 dc df dc ce  c9 d8 cf ce d3 d2 ca df  |................|
00000010  dc d1 d1 9f 87 9f 89 de  84 db 84 d8 8b 85 90 de  |................|
00000020  89 df 88 90 89 d8 85 d8  90 85 de 8b d8 90 d8 de  |................|
00000030  88 df df 85 d9 de 89 8d  d9 db 9f 91 9f ce dc d3  |................|
00000040  c9 dc 9f 87 9f 8f 89 d9  84 dc 85 de dc 90 8a df  |................|
00000050  8b 88 90 89 de 89 d9 90  dc 8a de de 90 df 8f 8d  |................|
00000060  d9 85 88 8a db 89 d8 8f  de 9f 91 9f db cf d2 ce  |................|
...
```

Could this just be encrypted...badly?

Indeed it is. The name of the key `"mask"` is a clue. This is encrypted using single-byte XOR encryption, and to decrypt, we just need to XOR each byte with the key, which happens to be the value of `"mask"`. The original text can be recovered with a few lines of Python code.

```
>>> import base64
>>> x = "xp/c0dzf3M7J2M/O09L......N6LjoSL3tmfwA=="
>>> ct = base64.b64decode(x)
>>> pt = b""
>>> for c in ct:
...     pt = pt + (c ^ 189).to_bytes()
...     
>>> print(pt)
b'{"alabastersnowball":"4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df","santa":"24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c","frostyborg":"7ce63fd4-7cdb-475a-ae4e-881efa9a7100","luigi":"e5a17f71-5b77-4dc8-9f4f-c4b29040c31c","jackfrost":"249d8b29-1960-42fb-b357-097d8bfb82d4","astrotroll":"b1e30b91-36de-4f0a-b3fb-8bf4969a45f6","icecracker":"f164a15d-f4eb-4d26-8a04-f92cfe3af4d4","elf":"6f4d2ee8-8db7-4f89-bef0-7ea89c6396cd"}'
```

So now we have the keys and IDs for all characters! We note that the keys for Alabaster and Santa are `4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df` and `24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c`, which match exactly the strings we observe in `"unlocked_character_keys"` in the save file. Could this give us access to more powerful characters if we add the keys to the `"unlocked_character_keys"` list?

### Save File Tampering
This is the final step in the challenge and a rather laborious one. We tamper with the save file, load game, play, observe and repeat until something works. The helper script [mksave.py](files/Pyramid/mksave.py) reads a file containing the JSON structure for a saved game and generates the binary and encoded save files out.bin and out.hhz. These files contain valid header and signature and should pass the first level check. We then load out.hhz into the game, play and observe the changes.

In this JSON structure, we changed `"total_wins"` to 1 and added all 8 character keys to the `"unlocked_character_keys"` list.

```
{
  "arcade_continue_pending": false,
  "arcade_elf_bonus_active": false,
  "arcade_elf_bonus_enabled": false,
  "arcade_tries_remaining": 3,
  "astro_support_marks": [],
  "astro_support_quadrant": 0,
  "casual_jack_support_thresholds": 0,
  "casual_jack_support_turns_remaining": 0,
  "expanded_tournament": false,
  "final_enemy_ids": [],
  "final_enemy_states": [],
  "final_jack_entry_quadrant": 0,
  "final_jack_intro_pending": false,
  "final_jack_opening_force_magic_after_miss": false,
  "final_jack_opening_super_attempted": false,
  "final_jack_phase_active": false,
  "final_jack_player_start_state": {},
  "first_match_music_played": true,
  "is_final_fight": false,
  "last_pve_battle_won": false,
  "player_character_id": "",
  "player_character_state": {},
  "pve_opponent_ids": [],
  "pve_opponent_index": 0,
  "pve_opponent_states": [],
  "pve_wins": 0,
  "run_match_history": [],
  "save_owner_token": "v1.0hXZBGQKVq_PbtlkplSCh7TXRRTY_s8pdBwRtr14Tx4",
  "saved_game_mode": "menu",
  "total_wins": 1,
  "tutorial_match_done": true,
  "tutorial_seen": true,
  "unlocked_character_keys": [
    "4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df",
    "24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c",
    "7ce63fd4-7cdb-475a-ae4e-881efa9a7100",
    "e5a17f71-5b77-4dc8-9f4f-c4b29040c31c",
    "249d8b29-1960-42fb-b357-097d8bfb82d4",
    "b1e30b91-36de-4f0a-b3fb-8bf4969a45f6",
    "f164a15d-f4eb-4d26-8a04-f92cfe3af4d4",
    "6f4d2ee8-8db7-4f89-bef0-7ea89c6396cd"
  ],
  "version": 1
}
```

Loading the save file for this JSON unlocked the Champion Circuit, but nothing very unusual happened gameplay wise. We were still not close to victory.

![Champion circuit](files/Pyramid/championscircuit.png)

The game did send a GET request to `/api/fighters/elf/bonus` and got this as the response:

```
{"fighter":{"anim_speeds":{"hit":2.0},"base_melee_damage":15,"base_ranged_damage":10,"character_description":"A legendary, over-the-top storyteller whose larger-than-life tales of impossible battles and heroic feats are fueled by pure enthusiasm and an unshakable desire for GLORY. Equal parts absurd and iconic, he embraces his contradictions with confidence, turning even the smallest moment into an epic saga while embodying the spirit of triumph, bravado, and unforgettable charm.\n\n\t\tConstantly running towards his next moment of glory, his energy charges faster while his super is available and he self-restores his super when reaching maximum energy.","color":"#df6d33","energy_gain_on_charge":25,"id":"elf","is_playable":true,"max_health":100,"name":"Elf The Dwarf","passives":{"glory_rush_bonus":5},"super_damage":40,"super_description":"Wave in an epic flyby and drop... no, RIDE the MOASB onto the launch quadrant. The blast hits every other quadrant and cannot be dodged. GLORY!","super_elf_airstrike":true,"super_name":"Glory Bomb"},"ok":true}
```

This looks formidable! The MOASB, or the Mother Of All Snow Bombs from a HHC challenge in recent years makes an appearance again. It was in a turn-based game from either 2024 or 2025 that involved slinging snow balls. Perhaps this is a clue that we should take on the Elf character. We were still unable to unlock and play as Elf using this save file.

We tried to change `"is_final_fight"` and `"last_pve_battle_won"` to `true`. We also set `"pve_wins"` and `"total_wins"` to a higher number, but these changes did not change things much.

In the midst of a match we observed this response originating from a request to `/api/pve`:

```
{"battle_id":"AIM458RuPk5K5-pzkqsG_454hI9uD2jq","elf_encounter_available":false,"ok":true,"progression":{"accepted_unlock_keys":["249d8b29-1960-42fb-b357-097d8bfb82d4","24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c","4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df","7ce63fd4-7cdb-475a-ae4e-881efa9a7100","b1e30b91-36de-4f0a-b3fb-8bf4969a45f6","e5a17f71-5b77-4dc8-9f4f-c4b29040c31c","f164a15d-f4eb-4d26-8a04-f92cfe3af4d4"],"all_non_elf_unlocked":true,"arcade_clear_count":0,"challenge_hacked_jack_verified":false,"elf_defeated_verified":false,"elf_unlocked":false,"hhc_completion":"not_earned","jack_defeated_verified":false,"modified_save_imported":false},
...
```

The Elf's unlock key is not present there, but we see descriptions about defeating Elf and Jack.

Unfortunately, we see that the Elf's key is rejected in the response from `/api/save/import` when we loaded the save file.

```
{"accepted_unlock_keys":["249d8b29-1960-42fb-b357-097d8bfb82d4","24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c","4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df","7ce63fd4-7cdb-475a-ae4e-881efa9a7100","b1e30b91-36de-4f0a-b3fb-8bf4969a45f6","e5a17f71-5b77-4dc8-9f4f-c4b29040c31c","f164a15d-f4eb-4d26-8a04-f92cfe3af4d4"],"all_non_elf_unlocked":true,"elf_unlocked":false,"ok":true,"ownership_verified":true,"rejected_unlock_keys":["6f4d2ee8-8db7-4f89-bef0-7ea89c6396cd"],"session_policy":"challenge","session_token":"48c767250baa48d3849dc8361a5dcb61"}
```

What would it take to unlock and play as the Elf character?

After more fiddling with the save file, this JSON here was found to work. One of the most significant change here is setting `"player_character_id"` to `"elf"` and setting the attributes in `"player_character_state"` with our desired values. It has been copied from a previous save file with certain values edited. The values for `"energy"`, `"health"`, `"max_energy"` and `"max_health"` have all been changed to 1000. In an actual match, this changed the health of our character but not the energy. Also included are all possible IDs in `"pve_opponent_ids"` and `"final_enemy_ids"`. The value for `"pve_opponent_index"` is set to 4, which means that the game starts at index = 4 in the `"pve_opponent_ids"` list. This refers to Jack Frost, so our first match is with him. We lowered our opponent's health and energy points in `"final_jack_player_start_state"` but that did not seem to have any effect.

```
{
  "arcade_continue_pending": false,
  "arcade_elf_bonus_active": true,
  "arcade_elf_bonus_enabled": true,
  "arcade_tries_remaining": 3,
  "astro_support_marks": [],
  "astro_support_quadrant": 0,
  "casual_jack_support_thresholds": 0,
  "casual_jack_support_turns_remaining": 0,
  "expanded_tournament": false,
  "final_enemy_ids": [
    "alabastersnowball",
    "santa",
    "frostyborg",
    "luigi",
    "jackfrost",
    "astrotroll",
    "icecracker",
    "elf"
  ],
  "final_enemy_states": [],
  "final_jack_entry_quadrant": 1,
  "final_jack_intro_pending": false,
  "final_jack_opening_force_magic_after_miss": false,
  "final_jack_opening_super_attempted": true,
  "final_jack_phase_active": true,
  "final_jack_player_start_state": {
    "alabaster_cycle_reset_pending_ui": false,
    "alabaster_used_core_actions": {},
    "arcade_use_random_ai_profile": false,
    "astro_mark_hit_streak": 0,
    "astro_mark_retreat_turns_remaining": 0,
    "astro_reposition_pending_mark_quadrant": 0,
    "can_use_super": false,
    "current_quadrant": 0,
    "defend_turns_remaining": 0,
    "energy": 10,
    "health": 10,
    "icecracker_collision_melee_bonus_turns_remaining": 0,
    "id": "jackfrost",
    "is_frozen": false,
    "max_energy": 50,
    "max_health": 50,
    "name": "Jack Frost",
    "packed_snow_quadrant": 0,
    "pending_powerup": "",
    "powerup_health_debuff_armed": false,
    "powerup_health_debuff_pending": false,
    "powerup_invuln": false,
    "powerup_invuln_penalty": false,
    "powerup_invuln_penalty_armed": false,
    "powerup_invuln_penalty_trigger_pending": false,
    "powerup_next_charge_reduction": 0,
    "powerup_next_charge_reduction_armed": 0,
    "powerup_overdrive": false,
    "powerup_overdrive_vulnerability": false,
    "powerup_overdrive_vulnerability_armed": false,
    "powerup_overdrive_vulnerability_trigger_pending": false,
    "powerup_super_recharged": false,
    "recent_astro_retask_hits": [],
    "recent_astro_retasks": [],
    "recent_incoming_attacks": [],
    "recent_move_quadrants": [],
    "super_buff_active": false,
    "super_laser_armed_next_turn": false,
    "super_laser_mark_turns": {},
    "super_laser_marks": [],
    "super_laser_turns_remaining": 0
  },
  "first_match_music_played": true,
  "is_final_fight": true,
  "last_pve_battle_won": true,
  "player_character_id": "elf",
  "player_character_state": {
    "alabaster_cycle_reset_pending_ui": false,
    "alabaster_used_core_actions": {},
    "arcade_use_random_ai_profile": false,
    "astro_mark_hit_streak": 0,
    "astro_mark_retreat_turns_remaining": 0,
    "astro_reposition_pending_mark_quadrant": 0,
    "can_use_super": true,
    "current_quadrant": 1,
    "defend_turns_remaining": 0,
    "energy": 1000,
    "health": 1000,
    "icecracker_collision_melee_bonus_turns_remaining": 0,
    "id": "elf",
    "is_frozen": false,
    "max_energy": 1000,
    "max_health": 1000,
    "name": "Elf The Dwarf",
    "packed_snow_quadrant": 0,
    "pending_powerup": "",
    "powerup_health_debuff_armed": false,
    "powerup_health_debuff_pending": false,
    "powerup_invuln": false,
    "powerup_invuln_penalty": false,
    "powerup_invuln_penalty_armed": false,
    "powerup_invuln_penalty_trigger_pending": false,
    "powerup_next_charge_reduction": 0,
    "powerup_next_charge_reduction_armed": 0,
    "powerup_overdrive": false,
    "powerup_overdrive_vulnerability": false,
    "powerup_overdrive_vulnerability_armed": false,
    "powerup_overdrive_vulnerability_trigger_pending": false,
    "powerup_super_recharged": false,
    "recent_astro_retask_hits": [],
    "recent_astro_retasks": [],
    "recent_incoming_attacks": [],
    "recent_move_quadrants": [],
    "super_buff_active": false,
    "super_laser_armed_next_turn": false,
    "super_laser_mark_turns": {},
    "super_laser_marks": [],
    "super_laser_turns_remaining": 0
  },
  "pve_opponent_ids": [
    "alabastersnowball",
    "santa",
    "frostyborg",
    "luigi",
    "jackfrost",
    "astrotroll",
    "icecracker",
    "elf"
  ],
  "pve_opponent_index": 4,
  "pve_opponent_states": [],
  "pve_wins": 8,
  "run_match_history": [],
  "save_owner_token": "v1.nNywu1hZ95g76-xKN0HXW6K0G6juhio2KMbaKNPweu8",
  "saved_game_mode": "pve",
  "total_wins": 8,
  "tutorial_match_done": true,
  "tutorial_seen": true,
  "unlocked_character_keys": [
    "4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df",
    "24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c",
    "7ce63fd4-7cdb-475a-ae4e-881efa9a7100",
    "e5a17f71-5b77-4dc8-9f4f-c4b29040c31c",
    "249d8b29-1960-42fb-b357-097d8bfb82d4",
    "b1e30b91-36de-4f0a-b3fb-8bf4969a45f6",
    "f164a15d-f4eb-4d26-8a04-f92cfe3af4d4",
    "6f4d2ee8-8db7-4f89-bef0-7ea89c6396cd"
  ],
  "version": 1
}
```

As a result, we became Elf and got to play Jack Frost, Astro Troll, Icecracker and Elf in that order before being declared champion. Using this save file our character starts with 1000 health points against the opponents' 100 points and it is *highly unlikely* that we lose! The challenge is completed once we have defeated all four opponents.

![Elf vs Astro final](files/Pyramid/elfvsastro-finalfight.png)

![Elf 1000 HP](files/Pyramid/elfvsastro1000health.png)

![Elf vs Elf](files/Pyramid/elfvselffinal.png)

![Champion](files/Pyramid/champion.png)

There are certainly many ways to generate save files that guarantee a win more efficiently but we did not dwell much longer, for we have the urgent task of stopping Jack Frost's evil plan ahead.
