# SANS Holiday Hack Challenge 2026
The game world of SANS Holiday Hack Challenge takes on an Egyptian theme this year with the usual characters from North Pole. More than 20 challenges are featured across a range of difficulty levels. The storyline comes with a plot twist. After the completion of a set of challenges, the North Pole crew discovers the truth as the Pyramid structure in the game turns into a spaceship preparing for launch, no thanks to the deeds of Jack Frost. Game locations undergo transformations. The Grand Gallery, for example, becomes the Constellation Command. New challenges get unlocked while we continue to work our way towards putting a stop to the launch in the final challenge Frostlink Sabotage.

The author has completed all challenges, including the bonus objectives, and wrote up the solution for all of them here. A number of classic games are featured, including Portal, Netwalk/Pipes, Joust and Guitar Hero. There are also challenges that are more of educational games rather than about finding and exploiting vulnerabilities. For anyone who wishes to become more proficient at specific Linux commands, CLI Whetstone remains very relevant even after completion. It is hoped that this challenge can remain online for as long as possible. There are always new techniques and technologies to get acquainted with in the world of security, and for the author in this year's HHC, it would be USB traffic analysis, memory hacking and kernel level programs.

AI tools have been instrumental in solving a number of challenges. Generally they were used to write code, make sense of output, for decompilation and for research. While the author is familiar with commonly used programming languages, it is at times much more efficient to use AI if the domain knowledge required is lacking. Also, AI generated code is not always perfect and we do always need to review before use. Compared to previous years, we felt that the completion of certain challenges took a much shorter time due to increased AI use. In our writeup, AI tools will be credited where their contribution had played a significant part in solving the challenge. 

On the other hand, words (and typos) in this report are entirely the author's own because he still believes in the process of handcrafting written words and would like to play an active part in it. AI generated text is not the author's own voice.

Beyond the challenges that award points, we have also included writeups for an Easter egg (see below) and the [two bonus challenges](Bonus.md). 

Finally, it should be noted that most of the scripts included with this report were written up in a quick-and-dirty manner and should not be used for anything serious. Some may be clunky but they get the job done!


## Challenges

1. [Castle Approach - DTMF | SARIF | Holiday Hack Hero | The Shared Responsibility Sorting Game](CastleApproach.md)
2. [Pyramid - Santa's Game of Ice | Holiday Hack Z: Freezer Dream Tournament](Pyramid.md)
3. [Passageway / Corridor - CLI Whetstone | Holiday Portal](Passageway.md)
4. [Subterranean Chamber / Satellite Assembly - 3D Jigsaw Puzzle | 3D Printer | Buffer Overflow](SubterraneanChamber.md)
5. [Queen's Chamber / Surveillance Room - The Eighth Glyph](QueensChamber.md)
6. [Grand Gallery / Constellation Command - Prishing | Kubernetes Introduction | Reversing Introduction | 5n4ck3y](GrandGallery.md)
7. [Antechamber / Vestibule - SQL Injection | Coldtrail](Antechamber.md)
8. [King's Chamber / Cockpit - Frostlink Router | Race Condition](KingsChamber.md)
9. [Cold Storage - CAPSTONE: Frostlink Sabotage](ColdStorage.md)
10. [Bonus Objective - NemeTwIISt](Bonus.md)


## Orientation
Our entry into the game world begins in the Orientation location. We are required to solve a verification puzzle before access is granted to the other locations. Nine photos are shown and we have to click on those that are human.

![Orientation](files/orientation.png)

The application source app.js contains this comment:

```
// The "photos". Not one of them is a human, which is the whole point: the
// right answer is to select nothing and press Verify. Clicking someone gets
// you a one-liner instead, and an introduction to this year's cast.
```

Of course! None of them is human. We just need to click on Verify and we will be on our way into the game world.


## Easter Egg at the Hat Stand
Wombley Cube runs a hat stand at a corner of the Pyramid scene in the game world. There, HHC participants can play tourists for a while and choose from a large range of six hats to wear for their journeys through the depths of the Pyramid.

![Hats](files/hats.png)

In midst of all that keyboard workout, the author could not help but be distracted by the unusual looking *red-and-white-striped hats* that some avatars were wearing. These were not amongst Wombley's offerings. There were challenges left to complete, notably Frostlink Sabotage and the bonus objectives, but the temptation to own a quirky piece of fashion was too great.

So the author took a peek under the hood. Whenever the player picks a hat at the stand, a POST request with this body is sent to the endpoint `/api/hat`:

```
{"rid":"<rid>","color":"amethyst"}
```

The server responds with this body here, and the player gets a new hat.

```
{"color":"amethyst","effect":"hat-pyramid_amethyst","ok":true,"uid":"<UID>"}
```

In app.js, the application's code, only 6 colors are declared.

```
  const COLORS = [
    { id: "emerald", label: "Emerald", quip: "Green as the oasis I have never once visited." },
    { id: "gold", label: "Gold", quip: "Pharaoh grade. Do not wear it near my accountant." },
    { id: "sapphire", label: "Sapphire", quip: "Cut from the coldest cube in the pyramid." },
    { id: "ruby", label: "Ruby", quip: "Bold! You will be visible from the next dune over." },
    { id: "amethyst", label: "Amethyst", quip: "Very mysterious. Nobody will ask you questions." },
    { id: "stone", label: "Stone", quip: "The classic. Cubes all the way down, as nature intended." },
  ];
```

One of the comments hint at more possibilities for the hats' IDs beyond the six here.

```
...  
  /* The turning hat on the plinth in the panel — what's on your head now.
   * The color worn may not be one from the table: the world accepts a few ids
   * this stand never displays, so render whatever came back rather than only
   * what we sell. The class name is scrubbed because it goes into markup. */
  function renderWorn() {
...
```

The author thought of looking through the application's code in more depth, but he had a spaceship launch to put an emergency stop to, so the next best alternative was to just...walk up to people ask them about their hat.

The keyboard warrior's equivalent, that is. It is observed that the game world receives messages from the WebSocket endpoint `wss://2026.holidayhackchallenge.com/ws` regularly, and information about users in the window is updated in the messages of `"type":"WS_USERS"` . A user's object has this format: 

```
{"<ID>":{"username":"<username>","avatar":"<avatar>","badge":["badge_base"],"effects":["hat-pyramid_stone"]}
```

The value of the `effects` key shows exactly the type of hat worn. To find out the ID for the hidden hat, player can move to a location where an avatar wearing the hat is seen (usually crowded locations such as Castle Approach and Pyramid are good bets), and inspect their `effects`. Those with the hidden hat have `"effects"` set as **`["hat-pyramid_candycane"]`**. So to get this hat from Wombley, we just need to intercept the POST request to `/api/hat`, set the value of the `"color"` key to `"candycane"` and forward it to the server.

```
{"rid":"<rid>","color":"candycane"}
```

![Candycane](files/hatstand.png)

Are there other hat designs? Possibly, but the author had to stop Jack Frost's spaceship launch plans and did not stay at the hat stand any longer.
