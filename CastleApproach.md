# Castle Approach
## DTMF
*Difficulty: 1 snowflake* | *Topic covered: Audio analysis*

The [audio file](files/CastleApproach/train_station.wav) used in this challenge comes from Shifty McShuffles. The clip is a recording that seems to be taken from a rather noisy train station. Heard starting at around the 1 minute mark is a series of 8 telephone keypad tones. The title of this challenge is an obvious clue. Fortunately, outside of infosec work, the author of this writeup had done some audio processing and was able to extract the required information rather quickly using [Audacity](https://www.audacityteam.org/), the free open-source audio editing application.

![Waveform](files/CastleApproach/dialtoneswaveform.png)

A series of eight tones can be heard starting at around 1 minute into the recording. [Dual-tone multi-frequency (DTMF) signaling](https://en.wikipedia.org/wiki/DTMF_signaling) is a familiar signaling system used in telecommunication systems. Each key on the touch-tone phone keypad is encoded as a superposition of two pure tones, e.g. "5" is a mix of 770 Hz and 1336 Hz as seen from the table on [this Wikipedia page](https://en.wikipedia.org/wiki/DTMF_signaling). 

To identify the number corresponding to the tone heard, select in the waveform in Audacity the time duration during which the tone is heard, then bring up the Frequency Analysis tool from the menu item Analyze > Plot Spectrum (this is as of version 3.7.9 of Audacity).

![Spectrum](files/CastleApproach/dialtone1.png)

Shown here are two obvious peaks. Audacity indicates its estimate of the frequency in the Peak field when the mouse is moved over the peaks. The frequencies of the peaks will not coincide exactly with the DTMF frequencies, so we just have to round it off to the nearest DTMF frequency. In the plot shown here, the peaks are closest to 770 Hz and 1209 Hz, which allows us to deduce that the key "4" is pressed in the recording.

Repeating this analysis for the remaining tones, we recover the code **41662890**, the flag for this challenge.

## SARIF
*Difficulty: 1 snowflake* | *Vulnerabilities covered: Hardcoding of secrets in code, SQL injection, command injection*

This is a short challenge that requires the player to fix code-related vulnerabilities and findings. Three vulnerabilities have been found in the script `registry.py` but the North Pole's AI agentic coding tool of choice ClausCode has run out of tokens and we need to propose fixes manually.

The fixes have been proposed in the results and we need to modify the affected lines.

![Findings](files/CastleApproach/SARIFFindings.png)

The first finding is the hardcoding of a secret HMAC key on line 11. This is not good practice because exposure of the source code or its history allows malicious actors to forge the signature for any message of their choosing. A better approach would be to read the secret from an environment variable. This line has been changed to `SECRET_KEY = os.environ.get('SECRET_KEY')`.

The second finding is related to SQL injection. Code on lines 30-31 run an SQL command by embedding user controlled input directly into a text string. Attackers can inject payloads such as `' OR 1=1--` to return all rows and cause unexpected results. The good practice is to use prepared statements. The line has been replaced with `"SELECT gift_name, sender FROM gifts WHERE recipient = ?", (recipient,)`.

The last finding is also an injection vulnerability but related to shell commands. The code on line 39 intends to write text to a certain log file but it does so by calling `os.system()` on a text string where part of it is user-controlled input text. Attackers can add to the command using shell metacharacters and execute arbitrary code. A better practice is to use Python's built in functions such as `open()` and `write()` to write to files. This line has been replaced with `open('/var/log/sleigh.log', 'a').write(f'Delivered to: {location}\n')`.

The resulting code is shown here.

![Findings](files/CastleApproach/SARIFFixed.png)

Once we are done, we simply click on the Propose Changes button to merge changes into the code. This concludes the challenge.

## Holiday Hack Hero
*Difficulty: 2 snowflakes* | *Vulnerabilities covered: Insufficient client data validation*

Holiday Hack Hero is SANS Holiday Hack's browser version of the popular video game [Guitar Hero](https://en.wikipedia.org/wiki/Guitar_Hero), first released in the 2000s. It is a type of rhythm game where the player tries to match notes of songs on a scrolling screen by pressing keys on the controller at the right moments, mimicking the guitar playing. The version here is played on the keyboard using the keys A, S, D, F, G and Space. No thanks to the lack of quick reflexes and coordination, the author failed miserably at the two difficulty levels.

![HeroEasy](files/CastleApproach/HeroScoreBoard.png)
![HeroHard](files/CastleApproach/HeroHardFail.png)

Luckily, the browser's developer mode is here to save the day.

Thankfully, the game's code is not obfuscated. We find in the file `game-common.js` the object `gameState` whose purpose is to keep track of real time stats such as the score, hits and misses etc.

```
const gameState = { 
    currentSong: null, 
    score: 0, 
    combo: 0, 
    maxCombo: 0, 
    hits: { perfect: 0, great: 0, good: 0, miss: 0 }, 
    flagsCaptured: [], 
    isPlaying: false, 
    startTime: 0, 
    starPower: 0, 
    starPowerActive: false, 
    starPowerDuration: 0 
};
```

Can we modify some of its values in the developer console?

The game also sends the score back to the server roughly once every 5 seconds via POST requests to the endpoint `/api/session/submit-score`, with a body of this format:

```
{"session_id":"a5b02ca9-f887-4dbc-8d11-c1c70a909907","song":"winter_oveland_short","accuracy":0,"score":0,"hits":{"perfect":0,"great":0,"good":0,"miss":36},"max_combo":0,"current_time":25050.36,"is_passing":false}
```

At the end of each game, the server sends back the final result. If the server trusts the client's completely and makes little effort to perform any sanity check of the client's data, perhaps we can tamper with the data sent back to the server and score a win.

There are probably multiple ways to do this. We found that resetting the values of `gameState.hits` and `gameState.score` using the browser's developer console affects the values submitted to the endpoint `/api/session/submit-score` immediately. We can, for example, run the following code in the console while the game is running without getting any runtime error.

```
gameState.hits={ perfect: 353, great: 0, good: 0, miss: 0 }
gameState.score=100000
```

This changes the data sent to the server and the in-game score display immediately. The client sets the tally of the hits to whatever we provided and increments the hit numbers from there.

There is one detail to note though. During our experimentation, we found that the server DOES perform a sanity check of the total hit count at the end of the game, so the sum of the hits ("perfect" + "great" + "good" + "miss") needs to add up to the expected number.

To "win" at the game, we simply wait for *just before the end of the game* to tamper with the `gameState` variables.  For the easy level song, which lasts about 150s, there is a total of 353 hits (we can observe this from multiple failed attempts), so running the two lines of code above works just fine.

For the hard level, there is total of 402 hits. The lines below executed at the right time should get us a win for the challenge and a place on the leaderboard.

```
gameState.hits={ perfect: 402, great: 0, good: 0, miss: 0 }
gameState.score=100500
```

![Hero easy cleared](files/CastleApproach/HeroBoardEasyCleared.png)

![Hero hard cleared](files/CastleApproach/HeroHardCleared.png)

## The Shared Responsibility Sorting Game 
*Difficulty: 1 snowflake* | *Vulnerabilities and topics covered: Information leakage, cloud governance*

This short challenge is a quiz on shared responsibility in the cloud. The customer (us) and the Cloud Service Provider (CSP) have different responsibilities when it comes to cloud operations and governance. There are 3 difficulty levels and the player *probably* (if the author remembers correctly) only has to pass one of them to complete this challenge. Each question presents a scenario and 3 available options: 1) we the customer handles it internally, 2) the CSP does, or 3) hire a contractor. We also have a certain budget and time to market. Each option comes with trade offs with respect to these factors. The player needs to ensure that he stays within budget and not take too much time.

We present a sample of 12 questions from a round of the Easy difficulty level and their answers here. Note that the set of questions may come in a different order and may not be exactly the same in a different session.

Luckily, the application leaks the answer beforehand! It makes a request to the `/api/game/event`  endpoint before a new question is displayed in order to get descriptions of the scenarios, choices etc. At the same time it provides feedback in advance for correct and incorrect answers. As we can see in this sample response here, the string for key "feedback_correct" is "Correct! Endpoint security and client-side device management is always the customer's responsibility. The CSP doesn't manage your employee devices." From this we know that the expected answer is the first option of handling this scenario internally.

```
{"id":"saas-endpoint-compromise","name":"Employee Laptop Compromised","category":"data","layer":"endpoint/client","description":"An employee's laptop is infected with an infostealer that harvests browser sessions and cached SaaS credentials. The attacker uses the stolen sessions to access your cloud environment.","correct_owner":{"IaaS":"player","PaaS":"player","SaaS":"player"},"difficulty":4,"options":[{"action":"handle_internally","label":"Contain & Respond","description":"Your team isolates the device, revokes all sessions, resets credentials, and reviews access logs."},{"action":"pass_to_csp","label":"CSP Should Detect This","description":"The cloud provider should detect and block compromised session tokens."},{"action":"use_contractor","label":"Hire a Contractor","description":"Engage an incident response firm to contain the breach and do forensics."}],"modifiers":["training","tools","burnout"],"applicable_models":["IaaS","PaaS","SaaS"],"feedback_correct":"Correct! Endpoint security and client-side device management is always the customer's responsibility. The CSP doesn't manage your employee devices.","feedback_incorrect":"Endpoint and device security is always YOUR responsibility. The CSP secures their platform, but your employees' devices and sessions are on you."}
```

**Over-Permissive IAM Role Found** 
*A security audit reveals a service account with admin-level permissions. It was created during initial setup and never scoped down. Multiple services use it.* 

A: Scope It Down (handle internally) 

**Managed Database Maintenance**
*Your managed database service announces a mandatory maintenance window for a critical security patch. It will cause 15 minutes of downtime.* 

A: CSP Handles It (pass to CSP) 

**Employee Laptop Compromised** 
*An employee's laptop is infected with an infostealer that harvests browser sessions and cached SaaS credentials. The attacker uses the stolen sessions to access your cloud environment.* 

A: Contain and Respond (handle internally)

**API Keys Committed to Git** 
*A developer accidentally pushed API keys and database credentials to a public GitHub repository. The commit was up for 4 hours before detection.* 

A: Rotate All Credentials (handle internally) 

**SaaS Security Settings Reverted** 
*After a SaaS platform update, several of your custom security policies — IP allowlisting, session timeouts, and sharing restrictions — were reset to less secure defaults.* 

A: Re-apply settings (handle internally) 

**Surprise Compliance Audit** 
*Regulators announce an unscheduled audit of your cloud operations. They want to see access logs, encryption configurations, and incident response documentation.* 

A: Prepare Documentation (handle internally) 

**Former Employee Still Has Access** 
*An internal audit reveals that 12 former employees still have active accounts in your SaaS applications, including two with admin privileges who left 6 months ago.* 

A: Revoke and Audit (handle internally) 

**Data Center Physical Breach Attempt** 
*News reports indicate an attempted physical break-in at one of your cloud provider's data centers. No systems were compromised, but it raises questions.* 

A: CSP Handles Physical (pass to CSP) 

**Insecure Third-Party Integration** 
*A third-party marketplace plugin you installed in your SaaS platform is found to have a backdoor. It has read access to all your tenant data through the API permissions you granted.* 

A: Revoke and Audit (handle internally)

**MFA Not Enforced on Admin Accounts** 
*A phishing attack compromises an admin account that had MFA disabled. The attacker exports your entire customer database before being detected.* 

A: Enforce MFA (handle internally) 

**DDoS Attack Incoming** 
*Your application is experiencing a volumetric DDoS attack. Traffic has spiked 50x and legitimate users can't reach your service.* 

A: CSP Mitigates DDoS (pass to CSP) 

**CPU Vulnerability (Spectre Variant)** 
*A new Spectre-class CPU vulnerability is announced. Cloud providers are releasing microcode updates, but some require instance reboots.* 

A: CSP Handles Hardware (pass to CSP)
