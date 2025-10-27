#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Data Structure Definition ---

// 1. The SongNode structure
// Each node holds a song title and pointers to the
// previous and next songs in the list.
typedef struct SongNode {
    char title[100];
    struct SongNode* prev;
    struct SongNode* next;
} SongNode;

// --- Global Pointers (Playlist State) ---

// We use global pointers to manage the playlist's state.
SongNode* head = NULL;          // Points to the first song in the list
SongNode* tail = NULL;          // Points to the last song in the list
SongNode* currentSong = NULL; // Points to the "currently playing" song

// --- Function Prototypes ---

void addSong(const char* title);
void playNext();
void playPrevious();
void displayPlaylist();
void freePlaylist();
void clearInputBuffer();

// --- Main Application ---

int main() {
    int choice;
    char titleBuffer[100];

    while (1) {
        printf("\n--- 🎶 C Music Player 🎶 ---\n");
        printf("1. Add Song\n");
        printf("2. Play Next Song\n");
        printf("3. Play Previous Song\n");
        printf("4. Show Full Playlist\n");
        printf("5. Exit\n");
        printf("-----------------------------\n");

        if (currentSong != NULL) {
            printf("▶️ Now Playing: %s\n", currentSong->title);
        } else {
            printf("▶️ Playlist is empty. Add a song!\n");
        }
        printf("-----------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer(); // Consume the newline

        switch (choice) {
            case 1:
                printf("Enter song title: ");
                fgets(titleBuffer, 100, stdin);
                titleBuffer[strcspn(titleBuffer, "\n")] = 0; // Remove newline
                addSong(titleBuffer);
                break;
            case 2:
                playNext();
                break;
            case 3:
                playPrevious();
                break;
            case 4:
                displayPlaylist();
                break;
            case 5:
                printf("Shutting down and freeing memory...\n");
                freePlaylist();
                return 0;
            default:
                printf("❌ Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// --- Function Implementations ---

// Utility function to clear the input buffer (stdin)
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Adds a new song to the end (tail) of the playlist
void addSong(const char* title) {
    // 1. Allocate memory for the new song
    SongNode* newNode = (SongNode*)malloc(sizeof(SongNode));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    strcpy(newNode->title, title);
    newNode->next = NULL;

    // 2. Handle the two cases:
    
    // Case 1: The playlist is empty
    if (head == NULL) {
        newNode->prev = NULL;
        head = newNode;
        tail = newNode;
        currentSong = newNode; // The first song added is the one now playing
    }
    // Case 2: The playlist is NOT empty
    else {
        newNode->prev = tail; // Link new node back to the old tail
        tail->next = newNode; // Link old tail forward to the new node
        tail = newNode;       // Update the global tail pointer
    }
    
    printf("✅ Added '%s' to the playlist.\n", title);
}

// Moves the 'currentSong' pointer to the next song
void playNext() {
    if (currentSong == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    // Check if there is a "next" song
    if (currentSong->next != NULL) {
        currentSong = currentSong->next;
        // printf("▶️ Now Playing: %s\n", currentSong->title);
    } else {
        printf("⏩ End of playlist.\n");
    }
}

// Moves the 'currentSong' pointer to the previous song
void playPrevious() {
    if (currentSong == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    // Check if there is a "previous" song
    if (currentSong->prev != NULL) {
        currentSong = currentSong->prev;
        // printf("▶️ Now Playing: %s\n", currentSong->title);
    } else {
        printf("⏪ Beginning of playlist.\n");
    }
}

// Traverses the list from head to tail and prints all songs
void displayPlaylist() {
    printf("\n--- Full Playlist ---\n");
    if (head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    SongNode* temp = head;
    int i = 1;
    while (temp != NULL) {
        // Add a marker to show the currently playing song
        if (temp == currentSong) {
            printf("  %d. %s  <-- ▶️\n", i, temp->title);
        } else {
            printf("  %d. %s\n", i, temp->title);
        }
        temp = temp->next;
        i++;
    }
}

// Frees all allocated memory to prevent leaks
void freePlaylist() {
    SongNode* current = head;
    SongNode* temp;

    while (current != NULL) {
        temp = current;          // Save the current node
        current = current->next; // Move to the next node
        free(temp);              // Free the saved node
    }

    // Reset all global pointers
    head = NULL;
    tail = NULL;
    currentSong = NULL;
}