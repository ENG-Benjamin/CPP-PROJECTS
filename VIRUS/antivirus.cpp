#include <iostream>
#include <fstream>
#include <string>
#include <dirent.h>
using namespace std;

// Removes all occurrences of a substring from text
void removeAll(string& text, const string& target) {
    size_t pos = 0;
    while ((pos = text.find(target, pos)) != string::npos) {
        text.erase(pos, target.size());
    }
}

int main() {
    const string emojis[] = {"😂", "🤡", "💀", "🔥", "💩", "😈", "🤪", "🙃", "🐸", "😭"};
    const string header = "[EMOJI-BOMB]\n";
    const string footerMarker = "\n-----\n";

    cout << "=== EMOJI BOMB ANTIVIRUS ===\n\n";

    DIR* dir = opendir(".");
    if (!dir) {
        cout << "Cannot open current directory.\n";
        return 1;
    }

    int fixedCount = 0;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        string name = entry->d_name;

        // Only process .txt files
        if (name.size() < 4 || name.substr(name.size() - 4) != ".txt")
            continue;

        // Read entire file
        ifstream in(name);
        if (!in) continue;
        string content((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        in.close();

        // Skip files that were not bombed
        if (content.find(header) != 0)
            continue;

        // 1. Strip [EMOJI-BOMB] header (and any leftover leading blank lines)
        content = content.substr(header.size());
        while (!content.empty() && content[0] == '\n')
            content.erase(0, 1);

        // 2. Strip the fake fix footer
        size_t footerPos = content.find(footerMarker);
        if (footerPos != string::npos)
            content = content.substr(0, footerPos);

        // 3. Remove all bomb emojis
        for (const string& emoji : emojis)
            removeAll(content, emoji);

        // Write cleaned content back
        ofstream out(name);
        if (!out) continue;
        out << content;

        cout << "CLEANED " << name << "\n";
        fixedCount++;
    }

    closedir(dir);
    cout << "\nDone. Cleaned " << fixedCount << " file(s).\n";
    return 0;
}
