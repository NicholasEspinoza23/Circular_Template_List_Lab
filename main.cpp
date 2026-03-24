//
// Nicholas Espinoza 3/21/26
//
#include <iostream>
#include <string>
#include <limits>
#include "Media.h"
#include "Podcast.h"
#include "Song.h"
#include "LinkedList.h"

// Utility function for string input
std::string getLineInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, input);
    return input;
}

// Utility function for int input
int getIntInput(const std::string& prompt) {
    int value;
    std::cout << prompt;

    while (!(std::cin >> value)) {
        std::cout << "Invalid input. Enter an integer: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return value;
}

// =======================
// MAIN PROGRAM
// =======================
int main() {
    LinkedList<Media> myPlaylist; // ✅ templated

    int choice = 0;

    std::cout << "🎧 Playlist Manager (Circular + Polymorphic)\n";

    // Starter data
    myPlaylist.insert(new Song("Bohemian Rhapsody", "Queen", 355));
    myPlaylist.insert(new Podcast("The Daily: AI Ethics", "Michael Barbaro", 145));
    myPlaylist.insert(new Song("Stairway to Heaven", "Led Zeppelin", 482));

    do {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Add Song\n";
        std::cout << "2. Add Podcast\n";
        std::cout << "3. Display Playlist\n";
        std::cout << "4. Play Next\n";
        std::cout << "5. Exit\n";
        std::cout << "Choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Exiting.\n";
            break;
        }

        switch (choice) {
            case 1: {
                std::string title = getLineInput("Song Title: ");
                std::string artist = getLineInput("Artist: ");
                int duration = getIntInput("Duration (seconds): ");

                myPlaylist.insert(new Song(title, artist, duration));
                std::cout << "[Song added]\n";
                break;
            }

            case 2: {
                std::string title = getLineInput("Podcast Title: ");
                std::string host = getLineInput("Host: ");
                int ep = getIntInput("Episode #: ");

                myPlaylist.insert(new Podcast(title, host, ep));
                std::cout << "[Podcast added]\n";
                break;
            }

            case 3:
                myPlaylist.displayList();
                break;

            case 4:
                myPlaylist.playNext(); // ✅ circular playback
                break;

            case 5:
                std::cout << "Goodbye!\n";
                break;

            default:
                std::cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}