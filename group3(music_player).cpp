#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <string>
#include <random>
using namespace std;
const int MAX_CATEGORIES = 6;

const string categories[MAX_CATEGORIES] = {
    "Pop", "Atif Aslam", "Pakistani", "Desi", "Taylor Swift", "Indie"
};

const string songs[MAX_CATEGORIES][5] = {
    {
      "C:/Users/hiba waseem/Desktop/songs/pop/leah kate 10 things I hate about you.wav",
        "C:/Users/hiba waseem/Desktop/songs/pop/sunflower.ogg",
        "C:/Users/hiba waseem/Desktop/songs/pop/until i found you.ogg",
        "C:/Users/hiba waseem/Desktop/songs/pop/gym class heroes.wav",
        "C:/Users/hiba waseem/Desktop/songs/pop/photograph.wav"
    },
    {
        "C:/Users/hiba waseem/Desktop/songs/Atif Aslam/jeena jeena.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Atif Aslam/pehli dafa.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Atif Aslam/tu jaane na.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Atif Aslam/tajdar e haram.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Atif Aslam/hona tha pyaar.ogg"
    },
    {
       "C:/Users/hiba waseem/Desktop/songs/pakistani/aitebar.ogg",
        "C:/Users/hiba waseem/Desktop/songs/pakistani/purani jeans aur guitar.ogg",
        "C:/Users/hiba waseem/Desktop/songs/pakistani/manmayal.ogg",
        "C:/Users/hiba waseem/Desktop/songs/pakistani/faasle.ogg",
        "C:/Users/hiba waseem/Desktop/songs/pakistani/aur tu hai kahan.ogg"
    },
    {
       "C:/Users/hiba waseem/Desktop/songs/desi/amplifier.ogg",
        "C:/Users/hiba waseem/Desktop/songs/desi/kunfayakun.ogg",
        "C:/Users/hiba waseem/Desktop/songs/desi/malang.ogg",
        "C:/Users/hiba waseem/Desktop/songs/desi/daghabaaz re.ogg",
        "C:/Users/hiba waseem/Desktop/songs/desi/tum hi ho.ogg"
    },
    {
                "C:/Users/hiba waseem/Desktop/songs/Taylor Swift/look what you made me do.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Taylor Swift/bad blood.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Taylor Swift/blank space.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Taylor Swift/lover.ogg",
        "C:/Users/hiba waseem/Desktop/songs/Taylor Swift/love story.ogg"
    },
    {
        "C:/Users/hiba waseem/Desktop/songs/indie/daddy issues.ogg",
        "C:/Users/hiba waseem/Desktop/songs/indie/I wanna be yours.ogg",
        "C:/Users/hiba waseem/Desktop/songs/indie/radiohead.ogg",
        "C:/Users/hiba waseem/Desktop/songs/indie/softcore.ogg",
        "C:/Users/hiba waseem/Desktop/songs/indie/the night we met.ogg"
    }
};
//extract the song name from file path
string getSongNameFromPath(const string& path) {
    size_t lastSlashPos = path.find_last_of("/\\");  
    string filename = path.substr(lastSlashPos + 1);  
    size_t extPos = filename.find_last_of(".");      
        filename = filename.substr(0, extPos);       
    if (extPos != string::npos) {                    
    }
    return filename;
}
struct SongNode {
    int songIndex; //song positon
    SongNode* next;
    SongNode* prev;

    SongNode(int index) : songIndex(index), next(nullptr), prev(nullptr) {}
};

struct SongQueue {
    int queue[100];
    int front, rear;

    SongQueue() : front(-1), rear(-1) {}

    bool isEmpty() {
        return front == -1;
    }

    bool isFull() {
        return rear == 99;
    }

    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue is full, cannot enqueue." << endl;
            return;
        }
        if (isEmpty()) {
            front = 0;
        }
        rear++;
        queue[rear] = value;
    }
    void resetQueue() {
        front = rear = -1;
    }
    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty, cannot dequeue." << endl;
            return -1;
        }
        int value = queue[front];
        if (front == rear) {
            front = rear = -1;
        }
        else {
            front++;
        }
        return value;
    }

    void displayQueue(const string songs[5]) { // Pass songs array(each element has string song path) 
        if (isEmpty()) {
            cout << "Queue is empty!" << endl;
            return;
        }
        cout << "Songs in queue:" << endl;
        for (int i = front; i <= rear; ++i) {
            cout << (i - front + 1) << ". " << getSongNameFromPath(songs[queue[i]]) << endl;//i-front+1 done to get display correct song num
        }                                                                                    //while queue[] holds indices of songs
    }

};

// MusicPlayer Class
class MusicPlayer {
public:
    string songs[5];
    int songCount;
    SongQueue songQueue;
    SongNode* head;
    SongNode* tail;
    SongNode* currentSongNode;
    sf::Music music;
    bool isPlaying;

public:
    MusicPlayer() : songCount(0), currentSongNode(nullptr), isPlaying(false), head(nullptr), tail(nullptr) {}

    void stopMusic() {
        if (isPlaying) {
            music.stop();
            isPlaying = false;
            cout << "Music stopped." << endl;
        }
    }
    void shuffleSongs() {
        random_device rd;      //generates seed
        mt19937 gen(rd());     //resposible for generating random num based on seed
        uniform_int_distribution<> dis(0, songCount - 1);        //ensures and specifies the range within which random num generated + no reps

        for (int i = 0; i < songCount; ++i) {
            int randIndex = dis(gen);            //generates random num
            swap(songs[i], songs[randIndex]);    //swaps actual index w new random
        }
        cout << "shuffled songs are: " << endl;
        displaySongList();
    }
    void playSongFromNode(SongNode* node) {
        if (node && music.openFromFile(songs[node->songIndex])) { //check node!=null+using songindex in node access song file in songs[] and tries opens 
            music.play();                              //if file opens play
            isPlaying = true;
            cout << "Now playing: " << getSongNameFromPath(songs[node->songIndex]) << endl;
        }
        else {
            cout << "Error: Could not load song." << endl;
        }
    }
    void loadSongs(const string categorySongs[], int count) { //called when a certain category selected by user
        stopMusic();
        songCount = count;          //set count to no of song in cateory

        // Reset linked list
        head = tail = currentSongNode = nullptr;

        for (int i = 0; i < count; ++i) {
            songs[i] = categorySongs[i];

            // Create a new node for each song
            SongNode* newNode = new SongNode(i);
            if (!head) {
                head = tail = newNode;
            }
            else {
                tail->next = newNode;
                newNode->prev = tail;
                tail = newNode;
            }
        }

        // Make it circular
        if (tail) {
            tail->next = head;
            head->prev = tail;
        }

        currentSongNode = head;    // Set current song as head of the list
    }

    void loadQSongs(const string categorySongs[], int count) {
        stopMusic();
        songCount = count;
        for (int i = 0; i < count; ++i) {
            songs[i] = categorySongs[i];
            songQueue.enqueue(i);
        }
    }

    void playQSong() {
        if (!songQueue.isEmpty()) {
            int songIndex = songQueue.dequeue();    //stores index of dequed song
            if (music.openFromFile(songs[songIndex])) {     //using stored index in the songs[] tries opening file
                music.play();
                isPlaying = true;
                cout << "Now playing: " << getSongNameFromPath(songs[songIndex]) << endl;
            }
            else {
                cout << "Error: Could not load song " << getSongNameFromPath(songs[songIndex]) << endl;
            }
        }
    }
    void playLSong() {
        if (currentSongNode) {
            playSongFromNode(currentSongNode);
        }
    }
    void addToQueue() {
        int songChoice;   //song number given by user
        char continueAdding = NULL;

        cout << "Enter the songs you want to add to the queue. After each selection, you'll be asked if you want to add more." << endl;
        songQueue.resetQueue();
        do {
            cout << "Available songs:" << endl;
            for (int i = 0; i < songCount; ++i) {
                cout << (i + 1) << ". " << getSongNameFromPath(songs[i]) << endl;
            }

            cout << "Choose a song number (1-" << songCount << "): ";
            cin >> songChoice;

            // error handling
            if (songChoice < 1 || songChoice > songCount) {
                cout << "Invalid choice. Please enter a number between 1 and " << songCount << "." << endl;
                cin >> songChoice;
            }

            // Add the selected song index to the queue
            songQueue.enqueue(songChoice - 1); // Adjusting for 0-based index
            cout << "Song added to queue: " << getSongNameFromPath(songs[songChoice - 1]) << endl;

            cout << "Do you want to add another song to the queue? (y/n): ";
            cin >> continueAdding;

            if ((continueAdding != 'y') && (continueAdding != 'Y') && (continueAdding != 'n') && (continueAdding != 'N')) {
                cout << "Wrong input please give in form of (y/n): ";
                cin >> continueAdding;
            }

        } while (continueAdding == 'y' || continueAdding == 'Y');

        // Display the current queue (if applicable)
        songQueue.displayQueue(songs);

        char input;
        cout << "Do you want to remove songs from the queue before playing them?Only the top song wpuld be removed.(y/n)";
        cin >> input;
        if (input == 'y' || input == 'Y') {
            songQueue.dequeue();
            cout << "your queue after removing the song: " << endl;
            songQueue.displayQueue(songs);
            cout << "Do you want to play the songs in queue? (Y/N)" << endl;
            char answer;
            cin >> answer;
            if (answer == 'y' || answer == 'Y') {
                do {
                    playQSong();  // Play the next song

                    if (!songQueue.isEmpty()) {
                        cout << "Do you want to play the next song in queue? (Y/N)" << endl;
                        cin >> answer;
                    }
                    else {
                        cout << "This is the last song in the queue, now the queue is empty." << endl;
                        break;  // Exit loop if the queue is empty
                    }
                } while (answer == 'y' || answer == 'Y');
            }
            else {
                return;
            }

        }
        else if (input == 'n' || input == 'N') {
            cout << "Do you want to play the songs in queue? (Y/N)" << endl;
            char answer;
            cin >> answer;

            if (answer == 'y' || answer == 'Y') {
                do {
                    playQSong();  // Play the next song

                    if (!songQueue.isEmpty()) {
                        cout << "Do you want to play the next song in queue? (Y/N)" << endl;
                        cin >> answer;
                    }
                    else {
                        cout << "This is the last song in the queue, now the queue is empty." << endl;
                        break;  // Exit loop if the queue is empty
                    }
                } while (answer == 'y' || answer == 'Y');
            }
            else {
                return;
            }
        }
        else {
            return;
        }
    }

    void nextSong() {
        if (currentSongNode) {
            currentSongNode = currentSongNode->next; // Move to the next song
            playSongFromNode(currentSongNode);
        }
    }


    void previousSong() {
        if (currentSongNode) {
            currentSongNode = currentSongNode->prev; // Move to the previous song
            playSongFromNode(currentSongNode);
        }
    }

    void displaySongList() const {
        cout << "Songs in category:" << endl;
        for (int i = 0; i < songCount; ++i) {
            cout << (i + 1) << ". " << getSongNameFromPath(songs[i]) << endl;
        }
    }
};
int main() {
    MusicPlayer player;
    int choice;
    string selectedCategory;

    while (true) {  // Main menu loop
        cout << "\nSelect a category:" << endl;
        for (int i = 0; i < MAX_CATEGORIES; ++i) {
            cout << (i + 1) << ". " << categories[i] << endl;
        }
        cout << "Enter category number (or 0 to exit): ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting program." << endl;
            break;
        }

        if (choice < 1 || choice > MAX_CATEGORIES) {
            cout << "Invalid category selection. Try again." << endl;
            continue;
        }

        int categoryIndex = choice - 1;
        selectedCategory = categories[categoryIndex];
        cout << "Selected category: " << selectedCategory << endl;

        player.loadSongs(songs[categoryIndex], 5);
        player.displaySongList();

        char playOption;
        cout << "Do you want to play these songs? (y/n): ";
        cin >> playOption;

        if (playOption == 'y' || playOption == 'Y') {
            int songChoice;
            while (true) {
                cout << "Enter song number to play (1-" << player.songCount
                    << ") or '0' to go back to category menu: ";
                cin >> songChoice;

                if (songChoice == 0) {
                    player.stopMusic();
                    break;  // Back to category selection menu
                }

                if (songChoice < 1 || songChoice > player.songCount) {
                    cout << "Invalid song number.\n";
                    continue;
                }

                // Play selected song
                player.stopMusic();
                player.music.openFromFile(player.songs[songChoice - 1]);
                player.music.play();
                player.isPlaying = true;

                cout << "Now playing: "
                    << getSongNameFromPath(player.songs[songChoice - 1]) << endl;
            }
        }

        // Optional: Category operations menu
        while (true) {
            cout << "\nCategory Menu Options:\n";
            cout << "1. Play Song\n2. Stop Song\n3. Add To Queue\n4. Next Song\n5. Previous Song\n6. Shuffle Songs\n7. Display categories\n8. Exit\n9. Select a Different Category\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                player.playLSong();
                break;
            case 2:
                player.stopMusic();
                break;
            case 3:
                player.addToQueue();
                break;
            case 4:
                player.nextSong();
                break;
            case 5:
                player.previousSong();
                break;
            case 6:
                player.shuffleSongs();
                break;
            case 7:
                for (int i = 0; i < MAX_CATEGORIES; ++i) {
                    cout << (i + 1) << ". " << categories[i] << endl;
                }
                break;
            case 8:
                cout << "Exiting program." << endl;
                return 0;
            case 9:
                goto CATEGORY_SELECTION;  // Jump back to category selection
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }
    CATEGORY_SELECTION:;
    }

    return 0;
}
