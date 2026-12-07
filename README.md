# Game Collection Tracker

An application for tracking games within a collection. Features include adding, viewing, searching, updating information, and removing games.

## Build
```bash
cmake -B build
cmake --build build
```

## Usage

### Commands
 - `add <title>` Adds a game to the collection.
 - `view [-verbose -v]` View games in collection.
 - `search [-title -t <title>] [-year -y <year>] [-publisher -p <publisher>] [-genre -g <genre>]` Search for games in the collection that fully or partially match all entered arguments. e.g WoW matches both WoW and WoW Classic
 - `update <target-title> [-title -t <new-title>] [-date -d <new-date>] [-publisher -p <new-publisher>] [-genre -g <new-genre>]` Update information of the target game in the collection.
 - `remove <title>` Remove a game from the collection.
 - `exit` Close the programme.

Note:
- Double quotes " " can be used to enter blank or multiple words values e.g. add "World of Warcraft"
- Angle brackets < > indicate positional arguments
- Hyphens \- indicate flagged arguments, which can go in any order and may or may not require a value e.g. search -year 1994 -t WoW
- Square brackets \[  ] indicate that an argument is optional e.g. view OR view -v


### Rules
- <title>
  - Must contain only standard chars, including spaces
  - Must not contain newline characters
  - Must not exceed 100 characters
  - Must not contain only whitespace
  - Must not duplicate an existing title
 - <date>
   - Must be in the form dd/mm/yy