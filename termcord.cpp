#include <iostream>
#include <thread>
#include <cstdlib>
#include <curl/curl.h>
#include <fstream>
#include <string>
using namespace std; 

string jsonEscape(const string& s) {
    string out;
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:   out += c;
        }
    }
    return out;
}

bool sendToDiscord(const string& webhookUrl, const string& message) {
    CURL* curl = curl_easy_init();
    if (!curl) return false;

    string body = "{\"content\": \"" + jsonEscape(message) + "\"}";

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, webhookUrl.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());

    CURLcode res = curl_easy_perform(curl);

    long status = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return res == CURLE_OK && status == 204;
}

int main () {
	curl_global_init(CURL_GLOBAL_DEFAULT);

	ifstream usr("usrdc.txt");
	ifstream pas("pssdc.txt");

	if (!pas || !usr) {
		cout << "Welcome to Private Discord chat. This is where you can chat in Discord without data collection!\n";
		string userName;
		cout << "Type your new username: ";
		cin >> userName;

		string passWord;
		cout << "Type your new password: ";
		cin >> passWord;

		ofstream usr("usrdc.txt");
		
		usr << userName << "";

		usr.close();
		
		ofstream pas("pssdc.txt");

		pas << passWord << "";

		pas.close();
	}

	string usrtext;
	string usrt;
	string psswrdt;
	string usrer;
	string psswrder;
	string passwrdtext;

	usr.close();
	pas.close();

	usr.open("usrdc.txt");
	pas.open("pssdc.txt");

	if (usr >> usrtext) {
		usrt = usrtext;
	}

	if (pas >> passwrdtext) {
		psswrdt = passwrdtext;
	}

	cout << "Type in your username: ";
	cin >> usrer;

	if (usrer != usrt) {
		cout << "Wrong username.\n";
	} else {
		cout << "Type in your password: ";
		cin >> psswrder;

		if (psswrder != psswrdt) {
			cout << "Wrong password.\n";
		} else {
			ifstream hook("wh.txt");

			if (!hook) {
				string webhook;

				ofstream hook("wh.txt");

				cout << "Welcome " << usrer << ". Enter your Discord webhook URL to get started.\n";
				cin >> webhook;

				hook << webhook << " is webhook";

				hook.close();
			}

			cout << "Welcome " << usrt << ".\n";
			cout << "A) Change my webhook URL. B) What is my current webhook URL. C) Start Chatting\n";

			char strt;

			cin >> strt;

			if (strt == 'A' || strt == 'a') {
				string newHook;

				cout << "Enter your new webhook URL:\n";
				cin >> newHook;

				ofstream hook("wh.txt");

				hook << newHook << " is webhook";

				hook.close();
			} else if (strt == 'B' || strt == 'b') {
				string hooka;

				if (hook >> hooka) {
					cout << "Your current webhook URL is " << hooka << "\n";
				}
			} else if (strt == 'C' || strt == 'c') {

				string url;
    				ifstream hook("wh.txt");
    				hook >> url;

    				string line;
    				getline(cin, line);

    				while (true) {
        				cout << "> ";
        				getline(cin, line);
        				if (line == "/quit") break;
        				if (line.empty()) continue;

        				if (sendToDiscord(url, line)) cout << "Sent.\n";
        				else cout << "Failed to send.\n";
    				}
			} else {
				cout << "That letter is not a part of the options.\n";
			}

		}
		}
	curl_global_cleanup();	
}
