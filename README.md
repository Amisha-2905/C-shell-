# C - Shell : A Bash Shell

This project presents a C implementation of the Bash shell.
<br>

## Functionalities

- **Display Information** : Displays the current user and hostname of the system

- **Input Handling** : Handle the input while taking care of the edge cases. The input can contain multiple commands but they should be separated by `;`. If the command is followed by `&`, it runs in background. It also incorporates the usage of pipes `|` , and angular brackets `>` and `>>` as used in normal shell.

## hop
- `hop [directory]` : Changes the current working directory to the specified one.
- `hop -` : Switches back to the previous directory.
- `hop ..` : Moves up one level in the directory hierarchy.
- `hop ~` : Navigates to the user's home directory.
<br>

## reveal
The `reveal` command displays the contents of a file.
- `reveal [file]` : Outputs the contents of the specified file to the terminal. The address of file can be relative or absolute.
    - -a Displays all the files including hidden files
    - -l Dispalys the information also about the files including permissions, data modified etc.
Example usage:

    ```
    reveal -l -a <address>
    ```

## log
The `log` command handles command history.
- `log` : Lists all previously executed commands.
- `log purge` : Clears the entire command history.
- `log execute [n]` : Re-executes the nth command from the history.

## proclore
The `proclore` command provides details about processes.

- `proclore [pid]` : Shows information about the process with the specified PID.
- `proclore` : Displays details about the current shell process

## system commands
System calls like cat, sleep , echo etc. work normally as they work on a normal terminal.

## seek
The `seek` command displays the contents of a file.
- `seek [file]` : Outputs the contents of the specified file to the terminal
    - -d : Only searches directories
    - -f : Only searches files
    - -e : Effective when exactly one file or directory is found. Prints the file output or changes the directory as appropriate. Requires appropriate permissions. If permissions are lacking, outputs "Missing permissions for task!"
    Example usage:

    ```
    seek -d -e <directory> <name>
    ```

## activities
It displays the status of all the processes that are currently running or are stopped by some other process which are spawned in this shell. they are displayed in lexicographical order.
It displays the name, process id and the status of the process.

## iMan
It fetches the man page of commands from internet.
    Example usage:

    ```
    iMan <command_name>
    ```

## Neonate
The command prints the Process-ID of the most recently created process on the system (you are not allowed to use system programs), this pid will be printed every [time_arg] seconds until the key ‘x’ is pressed.

    Example usage:

    ```
    neonate -n <time_args>
    ```

## fg and bg
fg <'pid'> <br>
Brings the running or stopped background process with corresponding pid to foreground, handing it the control of terminal. Print “No such process found”, if no process with given pid exists.
<br>
bg <'pid'>
<br>
Changes the state of a stopped background process to running (in the background). If a process with given pid does not exist, print “No such process found” to the terminal.