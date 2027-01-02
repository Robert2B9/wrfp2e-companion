# Companion app: design proposal

Status: **approved** (Robert, 2027-01-01): decisions D1 to D11 and the principles in section 9. Changes to this file go through a pull request.
Roles: Robert is supervisor and product owner. Claude is the developer.
Field list and earlier ideas (combat, battles, markets, creatures): characters/character-sheet-fields.md in the notes repo. Where the two differ, this file wins.

## 1. What we are building

An app for WFRP 2e, made for our own table. The GM hosts on his own PC. Players keep their sheets on their own PCs, work on them between sessions, and read what their characters are allowed to know.

**Requirements (from the GM, 2027-01-01)**

| ID | Requirement |
|---|---|
| R1 | C++ on PC first. Phone and browser must be possible later without rewriting the core |
| R2 | MVC, with adapters towards everything outside the core |
| R3 | The GM's PC hosts the session |
| R4 | Players can change their sheets on their own side, between sessions |
| R5 | Those changes reach the GM's copy at the next session, as in version control: the GM sees what changed and can ask why |
| R6 | Wiki with GM information, player information, and information one character has found but not shared |
| R7 | Personal notes |
| R8 | Roster games as well as party games |
| R9 | Encumbrance from the core rulebook, always on |
| R10 | Our own sheet, designed from scratch |
| R11 | Works both in the same room and with players at home (GM, 2027-01-01) |

**Not in the first version:** combat, overworld map, markets, mass battles. The design leaves room for them; no code is written for them.

## 2. Decisions

All approved 2027-01-01. New ones are added in docs/decisions/.

| # | Question | Proposal | Why | Given up |
|---|---|---|---|---|
| D1 | UI framework | **Qt 6 with Qt Quick** | One C++ code base for Windows, Android, iOS and browser | A large dependency and a second language (QML) for the screens |
| D2 | Connection | **WebSocket** instead of our own protocol on raw TCP | It runs on top of TCP, and browsers can use it. A raw TCP socket doesn't work properly in a browser build, which would break R1 | Building our own protocol from the bottom, which would teach more about networks |
| D3 | Version control | **Our own change history**, modelled on git, not git itself | Git compares lines of text. We want "WS +5%, 100 xp, not in his career", which is what the GM needs to see | We write the merging ourselves |
| D4 | Storage | **SQLite**, one file for each campaign | Survives crashes, easy to back up by copying a file | Not readable in a text editor; we add an export |
| D5 | Changes during a session | Wounds, Fortune, ammunition and conditions apply **at once** and are logged. XP, gear and money wait for the GM's yes | Nobody wants to approve every lost Wound | The GM must read the log to spot a wrong Wound count |
| D6 | A player with several characters | The wiki shows what the **active character** knows, not all of them together | Otherwise a roster leaks secrets between a player's own characters | The player has to switch character to look something up |
| D7 | Sharing what you found | Free within the same group. To someone elsewhere: waits for the GM | You can't tell someone who is three weeks away | One more thing for the GM to click |
| D8 | Personal notes | Stay on the player's PC. **The GM can't read them**, and the app says so | People write honestly only if that is true | If the PC dies, so do the notes, unless exported |
| D9 | Encumbrance reading | S x 10, Dwarfs S x 20; –1 M for each **full** 50 over (section 8) | The rule the book states first and gives an example for | The book's last line says (S + T) x 10 |
| D10 | Where the code lives | A **repo of its own**, apart from the notes. Public since 2027-01-02 (decision record 3); the notes stay private | The notes are full of GM secrets; code must be shareable with players or an employer without them | Two repos |
| D11 | Where rules and lore come from | They stay in the notes repo. The host builds a **rules pack** from it on the GM's PC (section 5b) | One source of truth; no book text or secrets in the code repo | An importer has to be written and kept in step with the notes' format |

Sources for D1 and D2: Qt's list of supported platforms (https://doc.qt.io/qt-6/supported-platforms.html) and its tracker on networking in browsers (https://bugreports.qt.io/browse/QTBUG-82898). Qt's open-source licence terms should be read before the app is given to anyone outside the group; not checked yet.

**Alternatives to D1 and D2, for the record** (from general knowledge, not tested)

| Instead of | Alternative | Why not here |
|---|---|---|
| Qt | Dear ImGui | Quick for tools, but made for developers; weak on long text, forms and phones |
| Qt | wxWidgets | Good on PC, no real path to phones |
| Qt | C++ core with a web page as the screen | The strongest rival: browser and phone for free. But a second language and web development to learn, and two worlds to debug |
| WebSocket | Raw TCP | Doesn't work properly in a browser build |
| WebSocket | HTTP requests | Fine for fetching, but the host can't easily push "you lost 4 Wounds" to a player |

If the test in M0 shows that Qt does badly in a browser, the third row is the plan B. The core would survive unchanged; that is what the adapters are for.

**C++ and review:** C++ was chosen partly in order to learn it. Every pull request explains C++ that has no counterpart in Java or C# (ownership, moves, headers).

## 3. Architecture

Ports and adapters, with MVC on the outside where the screens are. Dependencies point inwards only.

```mermaid
flowchart TD
  View["View: QML screens"] --> Controller["Controller: Qt objects"]
  Controller --> App["Application: use cases and ports"]
  App --> Domain["Domain: characters, rules, history, knowledge"]
  Net["WebSocket adapter"] --> App
  Store["SQLite adapter"] --> App
  Notes["Notes importer"] --> App
```

| Layer | Holds | May use | Never |
|---|---|---|---|
| **Domain** | Character, calculations, changes, revisions, audiences, roster | C++ standard library | Qt, files, network, clock |
| **Application** | Use cases ("submit draft", "accept change", "reveal section") and the ports | Domain | Qt, SQL |
| **Adapters** | SQLite, WebSocket, notes importer, system clock | Application, their own library | Each other |
| **UI** | QML views and controllers | Application | Rules. If a screen calculates something, it is a bug |

**MVC:** the *model* is the domain plus the use cases. The *view* is QML and only draws. The *controller* turns a click into a use case and hands the result to the view. (Qt has its own "model/view" idea for lists. That is a detail inside our view layer, not this model.)

**Ports** (small interfaces the application owns): `CampaignStore`, `Connection`, `Clock`, `IdSource`, `RulesSource`. A phone or browser version brings new adapters and screens; domain and application stay as they are.

**Two programs from the same parts:** the GM's host and the player's client. They differ in which use cases and screens they include. Being GM is decided by the host, never by a setting in the client.

## 4. Sheets with a history (R4, R5)

**Words we use**

| Word | Like in git | Meaning |
|---|---|---|
| Revision | commit | A set of changes with parent, author, time, reason and a hash |
| Change | (part of a diff) | One thing that happened: "bought WS +5% for 100 xp", "sold rope, +1 s" |
| Official history | main | The accepted revisions of a character. Only the host adds to it |
| Draft | branch | The player's own changes since the last official revision |
| Review | pull request | The GM goes through a draft |

```mermaid
sequenceDiagram
  participant P as Player's PC
  participant H as GM's host
  P->>P: Edits at home (draft on revision 12)
  P->>H: Next session: submits the draft
  H->>H: Checks the rules and raises flags
  H-->>P: GM asks "why 3 healing draughts?"
  P-->>H: Player answers
  H->>H: GM accepts or rejects each change
  H-->>P: Revision 13 is official
```

**The review screen** lists each change as old value, new value, reason and flags. The GM can accept, reject or ask, one by one or all together. A question holds back that change and whatever depends on it; the rest can go through.

**Flags the host raises by itself:**
- XP spent is more than XP earned.
- An advance, skill or talent that the current career doesn't offer.
- A starting characteristic was changed after creation.
- Money or an item appeared without a purchase, sale or reward behind it.
- A change without a reason, where one is needed.

A flag is a question to the GM, not a ban. The GM may always say yes.

**If the GM changed the sheet too** (loot, a lost hand): different fields merge by themselves. If both changed the same field, the GM sees both values and picks.

**Nothing is ever deleted.** Undo is a new revision that reverses an old one.

**What this protects against, and what it doesn't**
- A player *can* tamper with files on his own PC. It doesn't help him: the host compares with its own copy, so every difference shows up as a change.
- Nobody can prove a dice roll made at home. Rolls that matter (starting Wounds, 2d10 characteristics) should be made at the table or in the host.

## 5. Who knows what (R6, R7)

A wiki page is made of **sections**, each with its own ID and its own audience:

| Audience | Who sees it |
|---|---|
| Players | Everyone in the campaign |
| GM | Only the GM. **Also the default for anything unmarked** |
| Known by | The GM and the characters who hold it |

**Knowledge belongs to characters, not players.** When a character learns something, the host stores a *grant*: which section, which character, how he learned it, in which session. Sharing creates a new grant for the receiver, so the GM can always see who told whom.

- The host sends only what a player may see. Hidden text is never sent and then hidden on screen.
- Search, links and page counts must not reveal that hidden sections exist.
- **A grant can't be taken back in practice.** What has been on a player's PC has been read. The app asks the GM to confirm a reveal.
- **What a player writes** is either a *personal note* (D8) or a *shared note*, which follows the same audience rules as the wiki.

**Must be done first:** the notes mark GM secrets in a dozen ways, and "GM" sometimes only means "ruled by the GM" (TODO.md in the notes repo). Until that is one format, the importer treats every mixed file as GM only.

## 5b. Rules and lore: where they live (D11)

Three kinds of thing, in three places:

| What | Example | Lives in | Players get it |
|---|---|---|---|
| **Rules that calculate** | Encumbrance, skill totals, AP by location | The code, with a page reference and tests | In the app |
| **Rules that are lists, and lore** | Weapons, careers, spells, creatures, places | The notes repo, then the rules pack on the GM's PC | From the host, and only what they may see |
| **The campaign** | Sheets, history, who knows what, groups | The campaign file on the GM's PC | Their own part, from the host |

```mermaid
flowchart LR
  Repo["Notes repo (private)"] --> Importer["Importer, on the GM's PC"]
  Importer --> Pack["Rules pack (GM's PC)"]
  Pack --> Host["Host: picks out what each player may see"]
  Host --> Player["Player's PC: a local copy of that part"]
  Code["Code repo"] --> Host
```

**The notes repo is the source, not the database.** The importer reads it once, when the GM presses "update rules", and writes the rules pack: one SQLite file with indexes, like the campaign file. While you play, the app reads only that local file, which takes a fraction of a second even for a search through everything. The app needs neither GitHub nor the internet for it. In programmer's words: the notes are source code, the importer is the compiler, and the rules pack is the program.

- **Editing stays as it is:** rules and lore are changed in the notes. The GM then presses "update rules", sees what changed, and accepts it.
- **Players can work at home:** the part they may see is stored on their PC, so weapons, skills and careers are there without the host.
- **Nothing from the books or the notes goes into the code repo.** Its tests use a small invented set ("Test Sword, Enc 50"). The build fails if a rules pack is committed by mistake.
- **Allowed by list, not by guess:** until the GM marks have one format (TODO.md in the notes repo), the importer sends players only tables on an explicit list: weapons, armour, equipment, skills, talents and ordinary careers. The rest is GM only. Careers need care, since Skaven, Vampires and cultists are in the same file.
- **A sheet remembers which version of the rules it was made with,** so a changed price doesn't look like cheating.
- **When:** a small importer for weapons, armour, skills and careers in M2, since the sheet needs them. Lore in M6.

## 6. Roster games (R8)

| Record | Holds |
|---|---|
| Campaign | Players, characters, groups, sessions, house rules |
| Player | Name, the characters he owns |
| Character | Owner, state (active, resting, away, retired, dead), which group |
| Group | Its characters, where it is, its date in the game |
| Session | Real date, which characters took part, log |

**A party game is the simple case:** one group, one character for each player. Nothing else in the app needs to know the difference.

- Rewards go to the characters who took part, not to everyone.
- Each group has its own date, because one can be at sea for months while another stays in the colony. The app shows when two groups are out of step; the GM decides what to do about it.
- Goods may belong to a group or to the colony, not only to a character.

## 7. Our own sheet (R10)

One screen for each thing you do, not for each page of paper. Totals are always calculated, and each can show how it was worked out ("Ag 41, +10 mastery, –10 mail").

| Screen | Contents |
|---|---|
| **Play** | Wounds, Fortune, Fate, conditions; attacks with damage and the number to roll; AP by location; parry and dodge; Movement; actions as a reminder |
| **Character** | Identity, appearance, both profiles, social standing |
| **Skills and talents** | Basic skills always; advanced skills once learned. Filter on "what can I roll?" |
| **Gear** | Items by place (worn, backpack, mount, elsewhere), weapons, armour, money, Encumbrance with the next penalty |
| **Magic** | Only if the character has any. One spell to a block |
| **Career and XP** | Advances left, what is missing to finish the career, exits and their trappings, XP log |
| **Body and mind** | Insanity, disorders, mutations, lasting injuries |
| **Followers** | Henchmen and animals, with the same kind of record as creatures |
| **Story** | Background, allies and enemies, diary, notes |
| **History** | Revisions, the draft, the GM's questions |

## 8. Encumbrance (R9)

2e, 2eCore p. 103. Always on, so the –1 M for plate armour isn't used (2eCore p. 112: Encumbrance covers it).

- **Limit:** S x 10. Dwarfs S x 20. Horses and other dray animals S x 30.
- **Load:** items + weapons + armour + coins (50 coins = 5 Enc). Counted in tenths, never rounded.
- **Penalty:** –1 Movement for each full 50 over the limit.
- **Sturdy:** worn armour counts as 0 Enc. The –10% Ag for mail stays (errata v12).
- **Craftsmanship** changes the Enc of weapons and armour (2eCore pp. 107, 113).

**Our readings, where the book is unclear:** "each 50" means each *full* 50; coins count in tenths; Movement stops at 0. The last line on p. 103 says (S + T) x 10 instead; errata v12 has no entry for that page, so it is still open in the notes' shared/misprints.md. The limit is one replaceable rule in the code, so another ruling changes one class.

**Examples, which become tests** (gear: full plate 400, hand weapon 50, shield 50 = 500 Enc):

| Character | Limit | Over | Movement |
|---|---|---|---|
| Human, S 45 | 450 | 50 | 4 – 1 = **3** |
| Human, S 31 | 310 | 190 | 4 – 3 = **1** |
| Dwarf, S 35, Sturdy | 700 | 0 (100 carried) | **3** |

The second line shows that the rule is harsh: an average human in full plate can hardly walk. That is the book's rule, not a mistake in ours.

## 9. Quality

Approved 2027-01-01.

**Principles**
- **SOLID.** In practice: one reason to change for each class, small ports, and the core depends on interfaces it owns.
- **High cohesion, low coupling.** The layers in section 3 are checked by the build: the domain doesn't link to Qt at all.
- **KISS and YAGNI.** No code for combat or markets before their milestone.
- **DRY for rules.** Each rule exists in one place, with its page number in a comment.
- **Modern C++ (C++20).** No owning raw pointers, no global state, errors handled explicitly.

**Patterns, and only where they earn it:** Adapter (everything outside), Repository (storage), Command (each change), Strategy (rules the GM may replace, such as the Encumbrance limit), Observer (screens following the model).

**Qualities, in order of importance, and how we know**

| Quality | Test |
|---|---|
| Secrecy | For every message to a player: no text from a section he has no right to. Automatic test, in every build |
| Correct rules | Every calculation has tests with a page reference |
| Never lose a sheet | Stop the program in the middle of saving: at most the last change is gone |
| Portability | Core builds and passes its tests without Qt. A browser build runs in CI from M2 |
| Understandable | A reviewer who knows Java or C# can follow a pull request from its description |
| Fast enough | A sheet opens within 1 second; a lost Wound shows on the host within 1 second |

**Tools:** CMake, GitHub Actions, clang-format, clang-tidy, a unit test framework, and sanitizers for memory errors.

**Security:** each player joins with a personal invitation from the GM. Traffic is always encrypted, in the same room too. For players at home, the choice between a private network (VPN) and an opened port in the GM's router is made in M4; a private network is the safer start, since the host is then never open to the whole internet. The host treats everything a client sends as untrusted.

## 10. Milestones

Each ends with something that can be tried. The next starts only after approval.

| M | Result | Done when |
|---|---|---|
| **M0** | Foundation: repo, build, CI, empty window. A throwaway test that a Windows program *and* a browser page can reach the host | The green build, and both reached the host. If the browser fails, D1 and D2 are reopened |
| **M1** | Domain: character, profile, careers and their advances, skills, armour, Encumbrance. No screens | All rules tests pass, including section 8 |
| **M2** | Our sheet on one PC, saved to a file, with weapons, armour, skills and careers imported from the notes | Robert can create a character and use it at the table |
| **M3** | History: drafts, flags, review screen, on one PC | A cheating test character is caught on every point in section 4 |
| **M4** | Host and clients: invitations, sync, work offline, **from the same room and from home** | Two PCs; edit offline, reconnect, review. Once on the local network, once from another house |
| **M5** | Roster: groups, sessions, rewards | One party campaign and one roster campaign, same app |
| **M6** | Wiki: audiences, grants, sharing, notes | The secrecy test passes on the real notes. **Needs the GM marks in the notes repo's TODO.md** |
| Later | Combat, overworld, markets, battles | Own design documents |

IDs for campaign, player, group and character exist from M1, so that roster games don't force a rewrite in M5.

## 11. How we work together

| Step | Who |
|---|---|
| 1. Pick the next issue and say what "done" means | Robert |
| 2. Propose a solution if there is a real choice. Short decision record in `docs/decisions/` | Claude |
| 3. Approve, or ask for changes | Robert |
| 4. Branch, code, tests, pull request | Claude |
| 5. Review the pull request, try the app | Robert |
| 6. Fix, then merge | Claude fixes, **Robert merges** |

- **Claude never merges his own work** and never pushes to `main` in the code repo.
- **Small pull requests:** about 400 changed lines at most, tests not counted.
- **Each pull request says:** what, why, how to try it, what was left out, and where the developer is least sure.
- **The repo is the memory.** A new chat knows only what is written down, so every decision goes in `docs/decisions/`.

**Questions worth asking in review:** Does it do what the issue said? Is it in the right layer? Would a test fail if the rule were wrong? Can I explain it to someone else? What happens when it goes wrong?

## 12. Open questions

1. How many players and characters at most? Assumed: 10 players, 50 characters.
2. Sheet and wiki in English only? Assumed: yes.
