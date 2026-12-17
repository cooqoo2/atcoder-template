#include <bits/stdc++.h>
#include <filesystem>
namespace fs = std::filesystem;
using namespace std;

// ===== Settings =====
const fs::path baseDir = "C:/competitive-programming";
const string contest = "ABC";

const int begin_num = 500;
const optional<int> end_num = nullopt; // nullopt: only begin_num

const vector<string> levels = {"A"}; // e.g. {"A", "C-E", "Ex"}

const int mode = 0; // 0: range, 1: 0input.txt, 2: selected_numsに書かれた番号
const vector<int> selected_nums = {453, 457, 461};//飛び番の時とか
const bool dry_run = false; // true: 生成予定のファイル名だけ表示する　false:ファイルを生成
const bool create_input = true; // true：生成先のフォルダに 0input.txt がなければ作成
// ====================

string zeroPad(int n)
{
    ostringstream oss;
    oss << setw(3) << setfill('0') << n;
    return oss.str();
}

vector<string> expandLevels()
{
    vector<string> result;
    set<string> seen;
    auto add = [&](string s)
    {
        if (seen.insert(s).second) result.push_back(s);
    };

    for (string s : levels)
    {
        for (char& c : s)
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));

        if (s == "EX")
            add("Ex");
        else if (s.size() == 1 && 'A' <= s[0] && s[0] <= 'Z')
            add(s);
        else if (s.size() == 3 && s[1] == '-' &&
                 'A' <= s[0] && s[0] <= s[2] && s[2] <= 'Z')
        {
            for (char c = s[0]; c <= s[2]; c++)
                add(string(1, c));
        }
        else
            throw runtime_error("Invalid level: " + s);
    }

    if (result.empty()) throw runtime_error("No levels specified");
    return result;
}

set<int> getNumbers()
{
    set<int> nums;

    if (mode == 0)
    {
        int last = end_num.value_or(begin_num);

        if (begin_num <= 0 || last < begin_num)
            throw runtime_error("Invalid contest range");

        for (long long i = begin_num; i <= last; i++)
            nums.insert(static_cast<int>(i));
    }
    else if (mode == 1)
    {
        fs::path inputPath = fs::current_path() / "0input.txt";
        ifstream ifs(inputPath);
        if (!ifs) throw runtime_error("Cannot open: " + inputPath.string());

        // Supports whitespace, newlines and comma-separated numbers.
        string input((istreambuf_iterator<char>(ifs)),
                     istreambuf_iterator<char>());
        if (ifs.bad()) throw runtime_error("Cannot read: " + inputPath.string());
        replace(input.begin(), input.end(), ',', ' ');
        istringstream iss(input);
        string token;

        while (iss >> token)
        {
            if (!all_of(token.begin(), token.end(),
                        [](unsigned char c) { return c >= '0' && c <= '9'; }))
                throw runtime_error("Invalid contest number: " + token);
            nums.insert(stoi(token));
        }
    }
    else if (mode == 2)
    {
        nums.insert(selected_nums.begin(), selected_nums.end());
    }
    else
        throw runtime_error("Invalid mode");

    if (nums.empty() || *nums.begin() <= 0)
        throw runtime_error("No valid contest numbers");

    return nums;
}

int main()
{
    try
    {
        if (contest.empty() ||
            !all_of(contest.begin(), contest.end(),
                    [](unsigned char c) { return isalnum(c); }))
            throw runtime_error("Invalid contest type");

        fs::path templatePath = baseDir / "template" / "mytemplate.cpp";
        ifstream tmpl(templatePath, ios::binary);
        if (!tmpl) throw runtime_error("Cannot open: " + templatePath.string());

        string templateContent((istreambuf_iterator<char>(tmpl)),
                               istreambuf_iterator<char>());
        if (tmpl.bad() || templateContent.empty())
            throw runtime_error("Cannot read template or template is empty");

        auto problems = expandLevels();
        auto nums = getNumbers();

        int created = 0, skipped = 0, planned = 0;

        for (const string& level : problems)
        {
            fs::path outDir = baseDir / contest / level;

            if (!dry_run)
            {
                fs::create_directories(outDir);

                fs::path inputPath = outDir / "0input.txt";
                if (create_input && !fs::exists(inputPath))
                {
                    ofstream inputFile(inputPath);
                    if (!inputFile)
                        throw runtime_error("Cannot create: " + inputPath.string());
                }
            }

            for (int n : nums)
            {
                string filename = contest + "_" + zeroPad(n) + "_" + level + ".cpp";
                fs::path outPath = outDir / filename;

                if (fs::exists(outPath))
                {
                    cout << "Skipped: " << outPath.string() << "\n";
                    skipped++;
                    continue;
                }

                if (dry_run)
                {
                    cout << "Planned: " << outPath.string() << "\n";
                    planned++;
                    continue;
                }

                ofstream ofs(outPath, ios::binary);
                if (!ofs) throw runtime_error("Cannot create: " + outPath.string());
                ofs << templateContent;
                ofs.close();
                if (!ofs) throw runtime_error("Cannot write: " + outPath.string());

                cout << "Created: " << outPath.string() << "\n";
                created++;
            }
        }

        cout << "\nDone: " << created << " created, "
             << skipped << " skipped, " << planned << " planned\n";
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}

