#include <iostream>
#include <string>

using namespace std;

struct Song {
    string title;
    string artist;
    int ratings[3];
    Song *next;
    Song *prev;
};

class Playlist {
private:
    Song *head;
    Song *tail;
    Song *current;

public:
    Playlist() {
        head = nullptr;
        tail = nullptr;
        current = nullptr;
    }

    void addSong(string t, string a, int r[]) {
        Song *newSong = new Song;
        newSong->title = t;
        newSong->artist = a;
        for (int i = 0; i < 3; i++) {
            newSong->ratings[i] = r[i];
        }
        newSong->next = nullptr;
        newSong->prev = nullptr;

        if (head == nullptr) {
            head = tail = current = newSong;
        } else {
            tail->next = newSong;
            newSong->prev = tail;
            tail = newSong;
        }
    }

    void nextSong() {
        if (current != nullptr && current->next != nullptr) {
            current = current->next;
        }
    }

    void prevSong() {
        if (current != nullptr && current->prev != nullptr) {
            current = current->prev;
        }
    }

    void removeCurrent() {
        if (current == nullptr) return;

        Song *toDelete = current;

        if (toDelete->prev != nullptr) {
            toDelete->prev->next = toDelete->next;
        } else {
            head = toDelete->next;
        }

        if (toDelete->next != nullptr) {
            toDelete->next->prev = toDelete->prev;
            current = toDelete->next;
        } else {
            tail = toDelete->prev;
            current = tail;
        }

        delete toDelete;
    }

    void display() {
        if (head == nullptr) {
            cout << "\n[ List is Empty ]" << endl;
            return;
        }

        cout << "\n--- Music List ---" << endl;
        Song *temp = head;
        while (temp != nullptr) {
            if (temp == current) cout << "-> ";
            else cout << "   ";

            cout << temp->title << " - " << temp->artist << " | Points: ";
            for (int i = 0; i < 3; i++) {
                cout << temp->ratings[i] << (i < 2 ? ", " : "");
            }
            cout << endl;
            temp = temp->next;
        }
        cout << "----------------------" << endl;
    }
};

int main() {
    Playlist myPlaylist;
    int choice;

    do {
        myPlaylist.display();
        cout << "\n1. Add Song\n2. Next Song\n3. Previous Song\n4. Delete the Current Song\n0. Exit\nYour Choice: ";
        cin >> choice;

        if (choice == 1) {
            string t, a;
            int r[3];
            cout << "Name: "; cin.ignore(); getline(cin, t);
            cout << "Artist: "; getline(cin, a);
            cout << "3 Points (with space): ";
            cin >> r[0] >> r[1] >> r[2];
            myPlaylist.addSong(t, a, r);
        }
        else if (choice == 2) myPlaylist.nextSong();
        else if (choice == 3) myPlaylist.prevSong();
        else if (choice == 4) myPlaylist.removeCurrent();

    } while (choice != 0);

    return 0;
}
