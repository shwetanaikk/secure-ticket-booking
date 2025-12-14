#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// Simple XOR encryption for text
string encryptText(string text) {
    for (char &c : text) c ^= 5;
    return text;
}

// Extract a value from QUERY_STRING
string getValue(string query, string key) {
    size_t start = query.find(key + "=");
    if (start == string::npos) return "";
    start += key.length() + 1;

    size_t end = query.find("&", start);
    return query.substr(start, end - start);
}

int main() {

    // CGI header
    cout << "Content-Type: text/html; charset=utf-8\r\n\r\n";

    string query = getenv("QUERY_STRING") ? getenv("QUERY_STRING") : "";

    // Extract form fields
    string name   = getValue(query, "name");
    string from   = getValue(query, "from");
    string to     = getValue(query, "to");
    string seat   = getValue(query, "seat");
    string card   = getValue(query, "card");
    string amount = getValue(query, "amount");

    // -------------------- PAYMENT VALIDATION --------------------
    bool paymentSuccess = true;

    // Card must be EXACTLY 16 digits
    if (card.length() != 16) paymentSuccess = false;

    // Amount cannot be empty or 0
    if (amount == "" || amount == "0") paymentSuccess = false;

    // Payment failed → redirect
    if (!paymentSuccess) {
        cout << "<html><body>";
        cout << "<script>";
        cout << "window.location.href='/busproject/paymentfailed.html';";
        cout << "</script>";
        cout << "</body></html>";
        return 0;
    }

    // -------------------- CHECK SEAT AVAILABILITY --------------------
    ifstream in("secure_data.txt");
    string line;
    bool booked = false;

    while (getline(in, line)) {
        if (line.find("Seat:" + seat) != string::npos) {
            booked = true;
            break;
        }
    }
    in.close();

    if (booked) {
        cout << "<html><body>";
        cout << "<script>";
        cout << "window.location.href='/busproject/seatbooked.html';";
        cout << "</script>";
        cout << "</body></html>";
        return 0;
    }

    // -------------------- STORE BOOKING (SEAT NOT ENCRYPTED) --------------------
    ofstream out("secure_data.txt", ios::app);

    string data =
        "Name:"   + encryptText(name)   +
        "; From:" + encryptText(from)   +
        "; To:"   + encryptText(to)     +
        "; Seat:" + seat +               // DO NOT ENCRYPT SEAT NUMBER
        "; Amount:" + encryptText(amount) +
        "\n";

    out << data;
    out.close();

    // -------------------- REDIRECT TO RECEIPT PAGE --------------------
    cout << "<html><body>";
    cout << "<script>";
    cout << "window.location.href='/busproject/receipt.html?"
         << "name="   << name
         << "&from="  << from
         << "&to="    << to
         << "&seat="  << seat
         << "&amount="<< amount
         << "';";
    cout << "</script>";
    cout << "</body></html>";

    return 0;
}