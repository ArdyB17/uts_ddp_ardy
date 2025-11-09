#include <iostream>
#include <string>
#include <random>
#include <chrono>
#include <algorithm>
#include <cctype>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ==============================
// COLOR / ANSI HELPERS
// ==============================
bool enableAnsi()
{
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE)
        return false;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode))
        return false;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    return SetConsoleMode(hOut, dwMode);
#else
    return true;
#endif
}

const string RESET = "\x1b[0m";
const string BOLD = "\x1b[1m";
const string FG_WHITE = "\x1b[37m";
const string FG_BRIGHT_WHITE = "\x1b[97m";
const string FG_RED = "\x1b[31m";
const string FG_GREEN = "\x1b[32m";
const string FG_YELLOW = "\x1b[33m";
const string FG_CYAN = "\x1b[36m";
const string BG_BLUE = "\x1b[44m";
const string BG_DARKGRAY = "\x1b[100m";

// Helper print header dengan background
void printHeader(const string &title)
{
    cout << BG_BLUE << BOLD << FG_BRIGHT_WHITE
         << "\n"
         << string(40, ' ') << RESET << "\r"; // clear line base
    cout << BG_BLUE << BOLD << FG_BRIGHT_WHITE
         << "========== " << title << " ==========" << RESET << "\n";
}

// Helper garis pemisah berwarna
void printSeparator()
{
    cout << FG_CYAN << string(42, '=') << RESET << "\n";
}

// ==============================
// UTILITY FUNCTIONS
// ==============================

// Fungsi untuk generate kode acak sepanjang 'len' karakter
// Hanya pakai huruf kapital dan angka, hindari karakter ambigu seperti O/0, I/1, l
string genCode(int len)
{
    const string alphabet = "ABCDEFGHJKMNPQRSTUVWXYZ23456789";       // karakter aman
    random_device rd;                                                // sumber random hardware
    mt19937 rng(rd());                                               // random number generator
    uniform_int_distribution<int> dist(0, (int)alphabet.size() - 1); // range indeks

    string s;
    s.reserve(len); // alokasi memori dulu agar efisien
    for (int i = 0; i < len; ++i)
    {
        s.push_back(alphabet[dist(rng)]); // pilih karakter random
    }
    return s;
}

// Fungsi untuk ubah string jadi uppercase dan buang semua spasi
// Berguna agar input user case-insensitive dan spasi diabaikan
string upperNoSpace(string s)
{
    string t;
    t.reserve(s.size());
    for (char c : s)
    {
        if (!isspace(static_cast<unsigned char>(c)))
        {                                                                           // abaikan spasi
            t.push_back(static_cast<char>(toupper(static_cast<unsigned char>(c)))); // ubah jadi uppercase
        }
    }
    return t;
}

// ==============================
// CHALLENGE 1: KETIK ULANG KODE
// ==============================
bool codeChallenge(int timeLimitSec)
{
    cout << "\n[1] Ketik ulang kode acak (abaikan spasi & huruf besar/kecil). Batas waktu: "
         << timeLimitSec << " detik.\n";

    // Generate kode 5 karakter
    string code = genCode(5); // contoh: "B7K3Q"

    // Tampilkan kode dengan spasi di tengah biar lebih menarik
    string shown = code.substr(0, 2) + " " + code.substr(2);
    cout << "Kode: " << shown << "\n> ";

    // Mulai hitung waktu
    auto start = chrono::steady_clock::now();
    string input;
    getline(cin, input); // baca input user
    auto end = chrono::steady_clock::now();

    // Hitung durasi dalam detik
    double elapsed = chrono::duration<double>(end - start).count();

    // Cek apakah jawaban benar DAN waktu tidak melebihi batas
    bool ok = (upperNoSpace(input) == upperNoSpace(code)) && (elapsed <= timeLimitSec);

    if (!ok)
    {
        cout << "Gagal. Jawaban: \"" << input << "\" | Seharusnya: " << code
             << " | Waktu: " << elapsed << " dtk\n";
    }
    else
    {
        cout << "Berhasil. Waktu: " << elapsed << " dtk\n";
    }
    return ok;
}

// ==============================
// CHALLENGE 2: ARITMETIKA SEDERHANA
// ==============================
bool arithmeticChallenge(int timeLimitSec)
{
    cout << "\n[2] Jawab soal aritmetika sederhana. Batas waktu: "
         << timeLimitSec << " detik.\n";

    // Setup random
    random_device rd;
    mt19937 rng(rd());

    // Angka 1 digit saja (1-9)
    uniform_int_distribution<int> dist(1, 9);
    int a = dist(rng);
    int b = dist(rng);

    // Pilih operasi random: + atau -
    int op = dist(rng) % 2; // 0 atau 1
    int correct;
    string expr;

    if (op == 0)
    { // penjumlahan
        correct = a + b;
        expr = to_string(a) + " + " + to_string(b);
    }
    else
    { // pengurangan (pastikan hasil tidak negatif)
        if (a < b)
            swap(a, b); // tukar agar a >= b
        correct = a - b;
        expr = to_string(a) + " - " + to_string(b);
    }

    cout << "Hitung: " << expr << " = ?\n> ";

    // Mulai hitung waktu
    auto start = chrono::steady_clock::now();
    string line;
    getline(cin, line);
    auto end = chrono::steady_clock::now();

    // Hitung durasi
    double elapsed = chrono::duration<double>(end - start).count();

    // Validasi input: harus angka
    bool numeric = !line.empty();
    int ans = 0;
    if (numeric)
    {
        try
        {
            ans = stoi(line); // convert string ke integer
        }
        catch (...)
        {
            numeric = false; // kalau gagal convert, berarti bukan angka
        }
    }

    // Cek jawaban benar DAN waktu tidak melebihi batas
    bool ok = numeric && (ans == correct) && (elapsed <= timeLimitSec);

    if (!ok)
    {
        cout << "Gagal. Jawaban Anda: \"" << line << "\" | Seharusnya: " << correct
             << " | Waktu: " << elapsed << " dtk\n";
    }
    else
    {
        cout << "Berhasil. Waktu: " << elapsed << " dtk\n";
    }
    return ok;
}

// ==============================
// CHALLENGE 3: KETIK KALIMAT
// ==============================
bool typingSpeedChallenge(int timeLimitSec)
{
    cout << "\n[3] Ketik ulang kalimat berikut persis dalam " << timeLimitSec << " detik.\n";
    const string phrase = "Saya manusia, bukan robot.";
    cout << phrase << "\n> ";

    // Mulai hitung waktu
    auto start = chrono::steady_clock::now();
    string input;
    getline(cin, input);
    auto end = chrono::steady_clock::now();

    // Hitung durasi
    double elapsed = chrono::duration<double>(end - start).count();

    // Cek apakah input persis sama DAN waktu tidak melebihi batas
    bool ok = (input == phrase) && (elapsed <= timeLimitSec);

    if (!ok)
    {
        cout << "Gagal. Input: \"" << input << "\" | Waktu: " << elapsed << " dtk\n";
        cout << "Harus persis sama dengan kalimat di atas.\n";
    }
    else
    {
        cout << "Berhasil. Waktu: " << elapsed << " dtk\n";
    }
    return ok;
}

// ==============================
// MAIN PROGRAM
// ==============================
int main()
{
    bool retry = true; // flag untuk mengulang verifikasi

    while (retry)
    {
        cout << "\n========================================\n";
        cout << "=== Verifikasi Pengguna Manusia (CLI) ===\n";
        cout << "========================================\n";
        cout << "Lulus jika semua 3 tahap berhasil.\n";

        // Jalankan 3 tahap verifikasi
        // Batas waktu: 20 detik untuk kode & aritmetika, 25 detik untuk typing
        bool c1 = codeChallenge(20);
        bool c2 = arithmeticChallenge(20);
        bool c3 = typingSpeedChallenge(25);

        // Hitung skor
        int score = (c1 ? 1 : 0) + (c2 ? 1 : 0) + (c3 ? 1 : 0);

        cout << "\n========================================\n";
        cout << "Skor: " << score << "/3\n";

        if (score == 3)
        {
            cout << "Status: LULUS verifikasi. Selamat datang!\n";
            cout << "========================================\n";
            retry = false; // keluar dari loop
        }
        else
        {
            cout << "Status: TIDAK LULUS verifikasi.\n";
            cout << "========================================\n";

            // Tanya mau retry atau tidak
            cout << "\nIngin mengulang verifikasi? (y/n): ";
            char choice;
            cin >> choice;
            cin.ignore(10000, '\n'); // buang sisa input di buffer

            if (choice == 'y' || choice == 'Y')
            {
                retry = true; // ulang
            }
            else
            {
                retry = false; // keluar
                cout << "\n=== Verifikasi telah selesai ===\n";
            }
        }
    }

    return 0;
}