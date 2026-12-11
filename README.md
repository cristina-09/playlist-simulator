# Playlist Simulator

A music playlist simulator written in C, built on a circular singly linked list. Each song is a node in the list, and because the last song links back to the first, the playlist can be played continuously, like a playlist on repeat.

## Features

- **Add songs** at the end, at the beginning or after a song with a given ID.
- **Delete songs** from the beginning, from the end or by ID.
- **Display the playlist**, together with the song that is currently playing.
- **Playback:** play the current song or skip to the next one. After the last song, playback continues with the first.
- **Repeat:** play through the whole playlist once.
- **Memory management:** every node is allocated dynamically and all of them are freed when the program closes.

## How it works

Each song is stored in a node with an ID, a title, an artist, a duration in seconds and a pointer to the next node. Three global pointers keep track of the playlist:

- `first`: the first song;
- `last`: the last song;
- `current`: the song that is currently playing.

After every insertion, `make_circular()` links the last node back to the first one (`last->next = first`). Because the list has no end, it is traversed with a `do-while` loop that stops when it gets back to `first`.

When the current song is deleted, `current` moves to the next song, so it never points to freed memory. To free the list, `clear_list()` first breaks the circle (`last->next = NULL`) and then deletes the nodes one by one.

## Build and run

Compile with GCC: `gcc main.c -o playlist_simulator`, then run the program. The project can also be opened in Code::Blocks using `Playlist_Simulator.cbp`.

## Example run

```
===== PLAYLIST MENU =====
1. Add song at the end
2. Add song at the beginning
3. Add song after an ID
4. Delete the first song
5. Delete the last song
6. Delete song by ID
7. Show playlist
8. Play current song
9. Next song
10. Repeat playlist
0. Exit
Choose: 1
Enter song ID: 1
Enter title: Purple Rain
Enter artist: Prince
Enter duration (sec): 240

Choose: 1
Enter song ID: 2
Enter title: The Less I Know the Better
Enter artist: Tame Impala
Enter duration (sec): 216

Choose: 2
Enter song ID: 3
Enter title: SICKO MODE
Enter artist: Travis Scott
Enter duration (sec): 312

Choose: 7
Song 1: id=3 | Travis Scott - SICKO MODE | 312 sec
Song 2: id=1 | Prince - Purple Rain | 240 sec
Song 3: id=2 | Tame Impala - The Less I Know the Better | 216 sec
Current song: id=1 | Prince - Purple Rain

Choose: 8
PLAY: id=1 | Prince - Purple Rain | 240 sec

Choose: 9
PLAY: id=2 | Tame Impala - The Less I Know the Better | 216 sec

Choose: 6
ID of the song to delete: 1
The song with ID 1 has been deleted.

Choose: 10
Replay (one full loop):
-> Travis Scott - SICKO MODE (312 sec)
-> Tame Impala - The Less I Know the Better (216 sec)

Choose: 0
Bye!
```
