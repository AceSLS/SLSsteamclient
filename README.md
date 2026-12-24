# SLSsteamclient - Open source Steamclient cli


## What is this?

This is a repl to create and connect to a global steam instance, meaning you can either run it entirely standalone without Valve's
official Steamclient or in conjuction to it.
It's also possible to run a single command passed to it via a launch argument to make it possible to be used
entirely from/within wrappers.


### What works:

- Launching apps
- Installing/Uninstalling apps
- Setting launch options
- Changing beta versions

- Multiplayer
- Inviting friends
- Chatting with friends

- Cloud saves
- Changing steam settings


### What doesn't work:

- The steam overlay
- Workshop (doesn't seem to work with all games)


### TODO:

These are in no specifc order, just my plans for the future.

- Integrate [fzf](https://github.com/junegunn/fzf) for autocompletion
- Add support for caching new credentials
- Add setup to skip the need for a Steam install entirely


### How to

- To start a global steam instance run: ```USERNAME="youraccountname" ./wrap.sh```
- To connect to a global steam instance run: ```./run.sh -client``` This will start a repl where you can enter commands (get a list by entering help). Output of commands can be filtered by using ~. For example to list installed apps with "Dark" in their name you would run ```ami~dark```.
- To connect to a global steam instance in single command mode run ```./run.sh -client +your command goes here```. Remember to escape quotes as neccessary when doing this
