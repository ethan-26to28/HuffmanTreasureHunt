// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______________________  &  ______________________
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll checksum(const string &s)
{
    ll h = 0;
    for (unsigned char b : s)
        h = (h * 131 + b) % MOD;
    return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string &path)
{
    ifstream in(path, ios::binary);
    if (!in)
    {
        cerr << "Cannot open " << path << "\n";
        exit(1);
    }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string &path)
{
    istringstream in(readFile(path));
    string line;
    vector<string> parts;
    while (getline(in, line))
    {
        if (!line.empty() && line[0] == '#')
        {
            if (line.find("Part") != string::npos)
                parts.push_back("");
            continue;
        }
        if (parts.empty())
            parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string &s)
{
    string b;
    for (char c : s)
        if (c == '0' || c == '1')
            b += c;
    return b;
}

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.

string solveStep1()
{

    string text = readFile("s1_text.txt");
    unordered_map<char, int> count;

    for (char c : text)
    {
        count[c] += 1;
    }

    vector<pair<char, int>> count2(count.begin(), count.end());

    sort(count2.begin(), count2.end(), [](const auto &a, const auto &b)
         {
        if (a.second != b.second) {
            return a.second > b.second; 
        }
        return a.first < b.first; });

    string result = "";
    for (int i = 0; i < count2.size(); i++)
    {
        result += count2[i].first;
    }

    return result;
}
string solveStep2()
{
    map<string, char> stage_2step;
    vector<string> codes = partsOf("s2_table.txt");
    istringstream parta(codes[0]);
    string haff;
    int key;
    while (parta >> key >> haff)
    {
        stage_2step.insert({haff, char(key)});
    }
    string ban = codes[1];
    string decode = "";
    string track = "";

    for (int i = 0; i < ban.size(); i++)
    {
        decode += ban[i];
        if (stage_2step.count(decode))
        {
            track += stage_2step[decode];
            decode = "";
        }
    }
    return track;
}
string solveStep3() {
    map<string, char> stage_2step;
    vector<string> codes = partsOf("s2_table.txt");
    istringstream parta(codes[0]);
    string haff;
    int key;
    while (parta >> key >> haff){
        stage_2step.insert({haff, char(key)});
    }
    string ban = codes[1];
    string decode = "";
    string track = "";

for (int i = 0; i < ban.size(); i++)
{
    if (ban[i] != '0' && ban[i] != '1') continue;

    decode += ban[i];
    if (stage_2step.count(decode)){
        track += stage_2step[decode];
        decode = "";
    }
}

    return track;
 }
string solveStep4()
{
    vector<pair<int, char>> step_4;
    vector<string> code4 = partsOf("s4_queue.txt");
    istringstream part4(code4[0]);
    int m;
    char j;
    while (part4 >> m >> j)
    {
        step_4.emplace_back(m, j);
    }
    sort(step_4.begin(), step_4.end());
    string stage4_final;
    for (const auto &elt : step_4)
    {
        stage4_final += elt.second;
    }
    return stage4_final;
}

string solveStep5() { 
    vector<string> code5 = partsOf("s5_freq.txt");
    istringstream part5(code5[0]);
    
    struct Huffnode{
        int asiic;
        int freq;
        Huffnode* left;
        Huffnode* right;
    };
}

string solveStep6() { /* clue2_frequency_scroll.txt (in clue2.zip) */ return ""; }
string solveStep7() { /* s7_freq.txt            */ return ""; }
string solveStep8() { /* clue3_tree_map.txt     (in clue3.zip) */ return ""; }
string solveStep9() { /* s9_bits.txt            */ return ""; }
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char **argv)
{
    if (argc < 2)
    {
        cout << "Usage: ./huff <step 1-12>\n";
        return 0;
    }
    int step = atoi(argv[1]);
    string answer;
    switch (step)
    {
    case 1:
        answer = solveStep1();
        break;
    case 2:
        answer = solveStep2();
        break;
    case 3:
        answer = solveStep3();
        break;
    case 4:
        answer = solveStep4();
        break;
    case 5:
        answer = solveStep5();
        break;
    case 6:
        answer = solveStep6();
        break;
    case 7:
        answer = solveStep7();
        break;
    case 8:
        answer = solveStep8();
        break;
    case 9:
        answer = solveStep9();
        break;
    case 10:
        answer = solveStep10();
        break;
    case 11:
        answer = solveStep11();
        break;
    case 12:
        answer = solveStep12();
        break;
    default:
        cout << "Steps are 1-12\n";
        return 0;
    }
    cout << "Step " << step << " answer:\n"
         << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}
