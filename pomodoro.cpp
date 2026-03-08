#include <iostream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <unistd.h>
#include <termios.h>
#include <signal.h>
#include <vector>
#include <string>
#include <fstream>

using namespace std;
using namespace chrono;

#define CLEAR_SCREEN "\033[2J\033[H"
#define RED     "\033[38;5;196m"
#define ORANGE  "\033[38;5;208m"
#define YELLOW  "\033[38;5;226m"
#define GREEN   "\033[38;5;46m"
#define BLUE    "\033[38;5;27m"
#define INDIGO  "\033[38;5;93m"
#define VIOLET  "\033[38;5;201m"
#define MAGENTA "\033[38;5;201m"
#define RESET   "\033[0m"
#define SPACE_GRAY "\033[38;5;250m"
#define MIDNIGHT "\033[38;5;27m"
#define ALUMINUM "\033[38;5;255m"
#define COPPER "\033[38;5;202m"
#define LIGHT_SAND "\033[38;5;252m"
#define ITALIC "\033[3m"
#define BOLD "\033[1m"
#define FAINT "\033[2m"

vector<string> imacFrame = {
  "       ______________________________________________________________",
  "     .'  __________________________________________________________  '.",
  "     : .'                                                          '. :",
  "     | |      ________________________________________________      | |",
  "     | |    .:________________________________________________:.    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |                                                  |    | |",
  "     | |    |            __________________________            |    | |",
  "     | |    |           |  |  |  |  |  |  |  |  |  |           |    | |",
  "     | |    '.__________|__|__|__|__|__|__|__|__|__|__________.'    | |",
  "     | |                                                            | |",
  "     | |                            iMac                            | |",
  "     : '.__________________________________________________________.' :",
  "      \".____________________________\\__/____________________________.\"",
  "                                     ||",
  "                                     ||",
  "                                     ||",
  "                                  ___||___",
  "                            _.--\"\"   \"\"   \"\"--._",
  "                         .'\"       .-L-.        \"'.",
  "                       .'          : _ (           '.",
  "                     .'             \" \"              '.",
  "                    .'                                '.",
  "                    :         ________________         :",
  "                   .'       .'                '.       '.",
  "                   :        '.________________.'        :",
  "                   |----......______    ______......----|",
  "                   :                \"\"\"\"                :",
  "                   '.                                  .'",
  "                     \"-.____. . . . . . . . . . ____.-\"",
  "                            \"\"\"\"\"\"--------\"\"\"\"\"\""
};

vector<string> appleLogo = {
  RED     "                           .888                          " RESET,
  RED     "                         .88888.                        " RESET,
  ORANGE  "                       .8888888'                       " RESET,
  ORANGE  "                      .88888888'                      " RESET,
  YELLOW  "                      888888888                       " RESET,
  YELLOW  "                       88888'                         " RESET,
  GREEN   "      .88888888888888.   .88888888888888.             " RESET,
  GREEN   "   .88888888888888888888888888888888888888.           " RESET,
  BLUE    " .8888888888888888888888888888888888888888.           " RESET,
  BLUE    ".&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&'           " RESET,
  INDIGO  "&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&'             " RESET,
  INDIGO  "&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&'              " RESET,
  VIOLET  "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@:              " RESET,
  VIOLET  "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@:              " RESET,
  VIOLET  "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@:              " RESET,
  RED     "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%.           " RESET,
  RED     "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%.         " RESET,
  ORANGE  "`%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%.        " RESET,
  YELLOW  " `0000000000000000000000000000000000000000000'         " RESET,
  GREEN   "  `00000000000000000000000000000000000000000'          " RESET,
  BLUE    "   `000000000000000000000000000000000000000'           " RESET,
  INDIGO  "     `#####################################'           " RESET,
  VIOLET  "jgs    `#################################'             " RESET,
  RED     "         `##############''##############'             " RESET,
  RED     "           `\"\"\"\"\"\"\"\"\"'  `\"\"\"\"\"\"\"\"\"'                   " RESET
};

struct termios orig_termios;

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

void enableRawMode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disableRawMode);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

bool kbhit() {
    timeval tv = {0L, 0L};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO+1, &fds, NULL, NULL, &tv);
}

char getch() {
    char c;
    if (read(STDIN_FILENO, &c, 1) < 0) return 0;
    return c;
}

void printCentered(const string& text) {
    int width = 40;
    int padding = (width - text.length()) / 2;
    cout << string(padding, ' ') << text << endl;
}

void drawTimer(int min, int sec, const string& mode, float progress) {
    cout << CLEAR_SCREEN;

    // Draw iMac frame
    for (int i = 0; i < imacFrame.size(); ++i) {
        cout << imacFrame[i] << endl;
    }

    static int animFrame = 0;
    static int pulse = 0;
    static bool pulseUp = true;

    // All timer content will be printed inside the iMac screen area.
    // The screen area starts at row 7, column 35 (1-based).

    int baseRow = 7;    // Start row for timer content inside iMac screen
    int baseCol = 36;   // Start column for timer content inside iMac screen (shifted for better centering)
    int curRow = baseRow + 1;  // vertically shift content slightly lower

    // Mode Tag
    string color = mode == "STUDY" ? BLUE : RED;
    cout << "\033[" << curRow++ << ";" << baseCol << "H" << color << ITALIC << "[" << mode << "]" << RESET;

    // Animated Pulsing Dot Line
    const string dotColors[5] = {RED, ORANGE, YELLOW, GREEN, BLUE};
    int dotCount = static_cast<int>(round(progress * 5));
    cout << "\033[" << curRow++ << ";" << baseCol << "H";
    for (int i = 0; i < 5; ++i) {
        if (i < dotCount)
            cout << dotColors[i] << BOLD << "●" << " " << RESET;
        else
            cout << SPACE_GRAY << "○" << " " << RESET;
    }

    curRow++; // blank line

    // Giant Timer
    string timerStr = to_string(min / 10) + to_string(min % 10) + ":" + to_string(sec / 10) + to_string(sec % 10);
    cout << "\033[" << curRow++ << ";" << baseCol << "H" << BOLD << ALUMINUM << timerStr << RESET;

    curRow++; // blank line

    // Pulse arc
    const string arcColors[12] = {RED, ORANGE, YELLOW, GREEN, GREEN, BLUE, BLUE, INDIGO, INDIGO, VIOLET, VIOLET, RED};
    cout << "\033[" << curRow++ << ";" << baseCol << "H";
    for (int i = 0; i < 12; ++i) {
        if (i < static_cast<int>(progress * 12))
            cout << arcColors[i] << "━" << RESET;
        else
            cout << SPACE_GRAY << "━" << RESET;
    }

    // Zigzag accent
    cout << "\033[" << curRow++ << ";" << baseCol << "H";
    for (int i = 0; i < 12; ++i) {
        if ((i + animFrame) % 2 == 0)
            cout << FAINT << LIGHT_SAND << "╱" << RESET;
        else
            cout << FAINT << LIGHT_SAND << "╲" << RESET;
    }

    curRow++; // blank line

    // Rainbow triangles
    curRow++;
    cout << "\033[" << curRow++ << ";" << baseCol << "H" << "<";
    const string triColors[6] = {RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET};
    for (int i = 0; i < 6; ++i) {
        if (i < static_cast<int>(progress * 6))
            cout << triColors[i] << "▲" << RESET;
        else
            cout << SPACE_GRAY << "·" << RESET;
    }
    cout << ">";

    curRow++;

    // Controls
    cout << "\033[" << curRow++ << ";" << (baseCol - 14) << "H" << FAINT << SPACE_GRAY << "[space] pause  [r] reset  [q] quit" << RESET;

    // Floating Apple (replaced with colorized appleLogo, shifted to avoid overlap)
    for (int i = 0; i < appleLogo.size(); ++i) {
        int row = 4 + i;
        int col = 95;
        cout << "\033[" << row << ";" << col << "H" << appleLogo[i];
    }

    animFrame = (animFrame + 1) % 10;
    if (pulseUp) pulse++; else pulse--;
    if (pulse > 11 || pulse < 0) pulseUp = !pulseUp;

    cout << flush;
}

int promptDuration(const string& label, int defaultVal) {
    cout << FAINT << label << " [" << defaultVal << "]: " << RESET;
    string input;
    getline(cin, input);
    try {
        int val = stoi(input);
        return (val > 0 && val <= 60) ? val : defaultVal;
    } catch (...) {
        return defaultVal;
    }
}

void runSession(int durationMin, const string& mode, int& sessionCounter) {
    auto start = steady_clock::now();
    int totalSec = durationMin * 60;
    int elapsed = 0;
    bool paused = false;

    while (elapsed < totalSec) {
        if (!paused) {
            int rem = totalSec - elapsed;
            drawTimer(rem / 60, rem % 60, mode, static_cast<float>(elapsed) / totalSec);
        }

        auto loopStart = steady_clock::now();
        this_thread::sleep_for(milliseconds(1000));
        auto loopEnd = steady_clock::now();
        auto drift = duration_cast<milliseconds>(loopEnd - loopStart).count() - 1000;
        if (drift > 0) this_thread::sleep_for(milliseconds(drift));

        if (kbhit()) {
            char c = getch();
            if (c == 'q') exit(0);
            if (c == 'r') return;
            if (c == ' ') paused = !paused;
        }

        if (!paused) ++elapsed;
    }

    sessionCounter++;
}

int main() {
    cout << CLEAR_SCREEN;
    cout << ALUMINUM << ITALIC << "  study timer" << RESET << endl;
    cout << SPACE_GRAY << "  --------------------------------\n" << RESET << endl << endl;

    cout << FAINT << "  Set your durations (in minutes):\n" << RESET;
    int studyMin = promptDuration("  Study Duration", 25);
    int breakMin = promptDuration("  Break Duration", 5);

    cout << FAINT << "  Enable chime sound at session transitions? (y/N): " << RESET;
    string chimeInput;
    getline(cin, chimeInput);
    bool chimeEnabled = (!chimeInput.empty() && (chimeInput[0] == 'y' || chimeInput[0] == 'Y'));
    string chimePath = "/System/Library/Sounds/Glass.aiff";  // macOS default chime

    int longBreakMin = promptDuration("  Long Break Duration", 15);
    int longBreakFreq = promptDuration("  Long Break every N sessions", 4);

    enableRawMode();

    this_thread::sleep_for(chrono::seconds(1));

    int session = 0;
    ofstream logFile("session_log.txt", ios::app);
    auto timestamp = [] {
        time_t now = time(nullptr);
        char buf[64];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return string(buf);
    };
    while (true) {
        runSession(studyMin, "STUDY", session);
        logFile << timestamp() << " - Completed STUDY session (" << studyMin << " min)\n";
        if (chimeEnabled) system(("afplay " + chimePath + " &").c_str());

        if (session > 0 && session % longBreakFreq == 0) {
            runSession(longBreakMin, "LONG BREAK", session);
            logFile << timestamp() << " - Took LONG BREAK (" << longBreakMin << " min)\n";
            if (chimeEnabled) system(("afplay " + chimePath + " &").c_str());
        } else {
            runSession(breakMin, "BREAK", session);
            logFile << timestamp() << " - Took BREAK (" << breakMin << " min)\n";
            if (chimeEnabled) system(("afplay " + chimePath + " &").c_str());
        }

        cout << CLEAR_SCREEN;
        cout << MIDNIGHT << "\n\n   session complete. well done.\n" << RESET;
        // Pulsing dot animation
        for (int i = 0; i < 3; ++i) {
            cout << MIDNIGHT << "\n       ●" << flush;
            this_thread::sleep_for(chrono::milliseconds(400));
            cout << "\r       ○" << flush;
            this_thread::sleep_for(chrono::milliseconds(400));
        }
        cout << RESET << endl;
        if (chimeEnabled) system(("afplay " + chimePath + " &").c_str());
    }

    disableRawMode();
    return 0;
}