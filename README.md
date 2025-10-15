PPID Spoofing Attack Execution Demonstration

Step 1 – To start the attack demonstration, Opened Process Explorer, system informer, process hacker to verify the original Parent Process ID (PPID) of cherrytree.exe before spoofing. The properties showed explorer.exe as its legitimate parent, establishing a baseline for comparison after the spoofing attack.

Step 2 - After obtaining the file path from Visual Studio, Copy the file path. The executable  ConsoleApplication3.exe was generated in the specified debug folder, ready to be run in the terminal for the spoofing demonstration. 

Step 3 - Then opened the terminal and navigated to the specified file path using the cd command. After that, Used the ls command to list the directory contents and verified that the ConsoleApplication3.exe file was successfully generated and ready for execution.

Step 4 - After navigating to the directory, executed the file by typing .\ConsoleApplication3.exe in the terminal. Upon execution, cherrytree.exe launched. The terminal output displayed the current PID of (ConsoleApplication3.exe), the PID of Notepad.exe (the spoofed parent found by the code), and the PID of cherrytree.exe, confirming the PPID spoofing was successfully applied.

Step 5 — To confirm the PPID spoofing, opened System Informer and searched for cherrytree.exe. In the process properties for cherrytree.exe the Parent Process is shown as notepad.exe with PID XXXX. This confirms the spoofed PPID was applied to cherrytree.exe, even though Notepad did not legitimately launch it — demonstrating how process ancestry can be forged to hide malicious activity.
