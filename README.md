Termcord (Terminal – Discord) is a way users can send messages to discord using the terminal.

- The main benefit of Termcord is avoiding Discord’s hardware and system data collection.

To compile the source code, make sure you have libcurl installed on your machine.

For Debian / Ubuntu Machines: sudo apt install libcurl4-openssl-dev

For Fedora Machines: sudo dnf install libcurl-devel

For openSUSE Machines: sudo zypper install libcurl-devel

For Arch Linux Machines: sudo pacman -S curl

For Void Linux Machines: sudo xbps-install -S libcurl-devel

After installing libcurl, follow these steps:

Open terminal and type: cd [File location]

Then type and run: g++ termcord.cpp -o Termcord -lcurl

Before running it, type and enter: chmod +rwx Termcord

Then run: ./Termcord


How the program works

    1. The program starts by setting up libcurl and checking whether the login files exist.

    2. If they don't, it asks for a new username and password and saves them. It then reads the saved username and password from the files so that it can compare the inputs between them.
       
    3. Next, it asks for your username and password. If either one doesn't match it prints a message and stops.
       
    4. Once you're logged in, it checks whether the webhook file exists. If it doesn't, it asks for your Discord webhook URL and saves it there.
       
    5. The menu then asks you to choose options A, B, or C.
       
    6. Option A asks for a new webhook URL and overwrites the saved one. Option B prints the URL currently stored in the file. Option C starts chat mode, where the program reads the URL from the file and sends each line you type to Discord until you type and enter /quit.
       
    7. Any other letter prints a message saying it isn't a valid option.
       
    8. The helper functions do the sending. jsonEscape protects quotes, backslashes, and line breaks so they don't break the message format. sendToDiscord wraps your message in a small JSON object and sends it to the webhook as an HTTP POST request, and reports success only if Discord replies with the status 204. When the program stops it cleans up libcurl.


Limitations

There are multiple limitations to this program:

    • Discord can see your ip address which can be bypassed by using a VPN
    • The program only allows the user to send messages but not receive them
    • The user’s username, password, and webhook URL are saved in plain text
    • Messages are limited to 2000 characters
    • There can only be one user
    • Discord can still read your messages just like using the official app

Security Warning

Username, password, and the discord webhook URL ARE SAVED IN PLAIN TEXT.
