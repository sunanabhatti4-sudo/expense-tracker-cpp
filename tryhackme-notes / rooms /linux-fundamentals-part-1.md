# Linux Fundamentals — Part 1

- **Platform:** TryHackMe
- **Focus:** Basic CLI navigation, file inspection, and working with outputs

## Key Commands
- `whoami` — Current logged-in user check karta hai
- `pwd` — Current directory path dikhata hai
- `ls -la` — Hidden files aur permissions ke saath list dikhata hai
- `cd <dir>` — Folder change karne ke liye
- `cat <file>` — Chhoti file ka content print karta hai
- `find / -name <file> 2>/dev/null` — File search karte waqt permission errors hide karta hai

## Core Takeaways
- Linux case-sensitive hai (`File.txt` aur `file.txt` alag hain).
- Flags (`-l`, `-a`) commands ka behavior badalte hain; `man <cmd>` ya `--help` sabse fast reference hai.
- `2>/dev/null` noisy errors hata kar signal clear rakhta hai.
