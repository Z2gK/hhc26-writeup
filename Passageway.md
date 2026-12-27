# Passageway / Corridor

## CLI Whetstone
*Difficulty: 1 snowflake* | *Topic covered: Linux command line tools*

The objective of this challenge is to win at a timed quiz based on the Linux command `find`. Players can practise beforehand in the practice round before attempting the real thing, which covers the same set of questions. A correct answer score 1 point, with speed bonuses for the fastest answers. In order to score points, human players need to answer before the prediction engine does. To win, the player needs to score higher than their opponent and get at least 9 out of 12 questions correct.

Clicking on the "Sharpen" box on the main page brings the player to another page that shows a huge selection of Linux commands to choose from. Just click on the box for `find` to start the practice. Questions may not appear in a fixed order here, but they all reappear in the actual timed round. Practising questions in "Competent" difficulty should suffice. Most of them are of the fill-in-the-blank format. Instant feedback and explanation is provided. Here are the practice questions for `find`:

Q: Locate empty directories that could be cleaned up
`find . -type d ___`

A: `-empty`

Q: Find all README files regardless of case (readme, README, Readme)
`find . ___ 'readme*'`

A: `-iname`

Q: Find only directories named 'src' in the project
`find . -name 'src' -type ___ `

A: `d`

Q: Search for files named exactly 'config.json' in /etc
`find /etc ___ 'config.json'`

A: `-name`

Q: List all symbolic links in /usr/bin
`find /usr/bin -type ___`

A: `l`

Q: Display the filename on stdout after each match (default behavior)
`find . -name '*.txt' ___`

A: `-print`

Q: Find all zero-length files in the directory
`find . -type f ___`

A: `-empty`

Q: Output found filenames separated by null characters for xargs -0
`find . -name '*.tmp' ___`

A: `-print0`

Q: Delete all empty files from the temp directory
`find /tmp -type f ___ -delete`

A: `-empty`

Q: Locate all Python source files in the current directory tree
`find . ___ '*.py'`

A: `-name`

Q: Find all regular files (not directories or links) under /var/log
`find /var/log -type ___`

A: `f`

Q: Show found files in ls -dils format with inode and blocks
`find /tmp -type f ___`

A: `-ls`

During the practice round, questions repeat if the player had been slow in answering. To access the timed test, just click on the "The Stone's Trial" box on the main page. The set of questions used in the test are the same as in the practice round.

Once we have completed the challenge, the translation for **Inscription 5** is presented to us:

>**Many watchers surround the Earth without end.**

This page is a good resource for learning about Linux command line tools in a gamified environment. Hopefully it gets preserved somewhere even after this years' HHC goes offline at some point in the future.

## Holiday Portal
*Difficulty: 4 snowflakes* | *Topic covered: Memory exploitation*

Holiday Portal is based on the first-person puzzle-platform game [Portal](https://en.wikipedia.org/wiki/Portal_(video_game)) first released in 2007. The objective of this challenge is to complete all levels in the game either in two-player or single-player mode. Players can create portal ends using portal guns. This allows them to teleport from one end of the portal to another. They need to solve puzzles and avoid hazards along the way and eventually find their ways to the exit in the game world.

As suggested in one of the hints, we need a more unusual approach in single-player mode.

> Bring a friend for the gentler expedition: create a room, share its code, and divide the work between portals and pressure plates. Both explorers must gather at each exit. A lone explorer will need a much less ordinary way through.

Another hint mentions memory hacking tools (note that the second link does not work), which the single-player probably needs.

>The spectral apparatus keeps its live settings in memory. Pick up the ready-to-run compiled Windows build from the [ReClass.NET_Next releases](https://github.com/chrisjd20/ReClass.NET_Next/releases); no compiling required. Cheat Engine is another memory scanner that can do the same work. This [field demonstration](https://github.com/user-attachments/assets/7e127715-32db-42e2-93b8-8060091a1314) shows the ReClass process. You need a memory scanner, not just the maintenance console.

The author happens to be a solitary hunter who relishes the challenge of memory hacking, which is entirely new to him. And so, solo he goes.

For this challenge, only [Cheat Engine](https://www.cheatengine.org/) was used. The main idea here is to modify certain game parameters beyond their permitted range in order to produce unexpected game behaviors. For anyone new to memory hacking, it is *highly recommended* that they go through Cheat Engine's excellent multi-topic tutorial bundled with their program before attempting this challenge. Various tutorial walkthroughs are also available on YouTube. For this challenge, the most we need to know as far as memory hacking goes is the tampering of a single parameter. There is no need to go into more advanced topics such as identifying structures or multilevel pointers.

In this writeup, we will not describe the process of completing all nine levels of this challenge because the it is largely the same for each.

First, we launch Holiday Portal and Cheat Engine. Chrome and Safari browsers are recommended. We need to know the process ID of Holiday Portal in order for Cheat Engine to know where to attach itself. In Chrome, we bring up the Task Manager by clicking on the three dots on the top right corner of the windows, then select More tools>Task manager. Then note the process ID for the Holiday Portal tab.

![PID](files/Passageway/taskmgr.png)

In Cheat Engine, click on the menu item File>Open Process to see the list of processes running. The process IDs for all processes are shown in hexadecimal, so we would need to convert. Select the correct process for Holiday Portal and click the Open button.

The game has a debug console which can be activate by pressing the backtick key "\`". We can view the commands by running `help`. The console allows us to change certain game parameters. The value for `ghost` however, is restricted to the range 0.00 to 0.35. Attempting to set its value to 0.5, for example, returns an error.

![ghost error](files/Passageway/ghosterror.png)

Using Cheat Engine, we can overcome this limitation. We first need it to help us identify the memory location of this value. Once the location has been identified, we edit the value from Cheat Engine directly.

From the debug console, run the command `ghost 0.1`. In the Cheat Engine main window, click on the "New Scan" button, enter `0.10000` in the "Value" text box, and select "Double" for the "Value Type" drop-down, then click on "First Scan". This will find all memory locations with this value. Note that for doubles, we need to specify `0.10000` rather than `0.1` as Cheat Engine tends to look for values that are "just close enough to 0.1 but not exactly" in the latter case, which is not what we want.

Next, we change the `ghost` value to `0.2` by running the command `ghost 0.2` in the debug console. In Cheat Engine, enter `0.2000` in the "Value" text box and click on "Next Scan". We should have only one memory location shortlisted in the list on the left. Double click it to add it to the saved location in the list at the bottom.

![Second scan](files/Passageway/secondscan.png)

Then double click on the value stored at that memory location in that list and change it to 0.95.

![Second scan](files/Passageway/ghostfly.png)

![ghost large value](files/Passageway/ghostconsole.png)

And that's it! We should be able to float and walk through walls and doors, and even outside the game world. Use the keys W, A, S, D to move forward, backward, left and right. To ascend and descend, use the spacebar and CTRL. To enter exits, however, we need to turn off our special ability and touch ground first.

![Flying](files/Passageway/flying.png)

The same strategy should work for all 9 levels of this challenge. The addresses for the `ghost` value change between levels, and we need to repeat this process of searching and resetting. We also need to be cautious about snow turrets which appear in some of the later levels. Floating in midair does not make us immune to the turrets. In Level 6 "Turret Trouble", one of these fire directly into the exit, and to pass this level requires us to fly, find the cube hidden nearby and use it to damage the turret.

![Completion](files/Passageway/holidayportaldone.png)

We are presented with **Inscription 5** when this challenge is completed:

> **Many watchers surround the Earth without end.**

### Other Observations
There is a WebSocket address on the landing page which we did not investigate. It seems to be for "development" purpose and could point to an alternative way to win the game.

![WS](files/Passageway/ws.png)

In addition, when we click on the leaderboard link, we notice something rather odd. The game only has 9 levels, but we see records up to level 99. Players on the leaderboard mostly finish in milliseconds timing!

![Leaderboard](files/Passageway/leaderboard.png)

It is quite likely there is another way to complete this challenge. Perhaps we will return another day to find it.