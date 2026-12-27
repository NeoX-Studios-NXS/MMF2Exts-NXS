**Conditions:**
1. On Error (Immediate)
True when the extension encounters an error.

2. File
   
   1. Is File Open?
   True if a file is open (Negatable).

   2. On File Open (Immediate)
   True when the extension opens a file.

   3. On File Close (Immediate)
   True when the extension closes a file.

3. Lines

   1. Does current line contain?
   True if the current line contains X (Negatable).

   2. Does specific line contain?
   True if a specific line contains X (Negatable).

4. On Search Success (Immediate)
True when a line search is successful.

5. On Loop "loopname" (Immediate)
True when an iteration of "loopname" is called.

**Actions:**

1. File

   1. Load text from file
   Loads text from file with a designated filepath. 
   ERRORS: F

   2. Load text from string
   Loads text from a string.

   3. Close
   Closes the current file/text. 
   ERRORS: N

   4. Save
   Saves the current file. 
   ERRORS: N, D

   5. Save as
   Saves the current text to a file.
   ERRORS: F, N

2. Navigation

   1. Next line
   Navigates to the next line.
   ERRORS: N, L

   2. Next searched line
   Navigates to the next line that was indexed by "Search lines."
   ERRORS: N, L, S

   3. Previous line
   Navigates to the previous line.
   ERRORS: N, P

   4. Previous searched line
   Navigates to the previous line that was indexed by "Search lines."
   ERRORS: N, P, S

   5. First line
   Navigates to the first line.
   ERRORS: N

   6. First searched line
   Navigates to the first line that was indexed by "Search lines."
   ERRORS: N, S

   7. Last line
   Navigates to the last line.
   ERRORS: N

   8. Last searched line
   Navigates to the last line that was indexed by "Search lines."
   ERRORS: N, S

   9. Go to line
   Navigates to a specific line.
   ERRORS: N, I

3. Filter

   1. Add filter
   Adds a search filter.

   2. Remove filter
   Removes a search filter.
   ERRORS: T

   3. Clear filters
   Clears all search filters.
   ERRORS: E

   4. Search lines
   Searches & indexes lines by filter. Throws an error if no filters are set, if no results are found or if no file is loaded.
   ERRORS: N, E, R

4. Editing

   1. Replace

      1. Replace word
      Replaces a word in the current line with X.
      ERRORS: N, W
   
      2. Replace word by index
      Replaces a word in a specific line with X.
      ERRORS: N, I, W

      3. Replace all word instances
      Replaces all instances of a word with X.
      ERRORS: N, W

      4. Replace line
      Clears the current line, and replaces it with X.
      ERRORS: N

      5. Replace line by index
      Clears a specific line, and replaces it with X.
      ERRORS: N, I

      6. Replace all lines
      Replaces all lines with X.
      ERRORS: N

   2. Add

      1. Add word
      Adds X to the end of the current line.
      ERRORS: N

      2. Add word by index
      Adds X to the end of a specific line.
      ERRORS: N, I

      3. Add word to all
      Adds X to the end of all lines.
      ERRORS: N

      4. Add line
      Adds a new line containing X at the end of the file.
      ERRORS: N

   3. Subtract

      1. Subtract word
      Removes X from the current line.
      ERRORS: N, W

      2. Subtract word by index
      Removes X from a specific line.
      ERRORS: N, I, W

      3. Subtract word from all
      Removes X from all lines.
      ERRORS: N, W

      4. Subtract line
      Removes the current line.
      ERRORS: N

      5. Subtract line by index
      Removes a specific line.
      ERRORS: N, I

   4. Insert

      1. Insert word
      Inserts X into the current line at Y.
      ERRORS: N, I

      2. Insert word by index
      Inserts X into a specific line at Y.
      ERRORS: N, I

      3. Insert word into all
      Inserts X into all lines at Y.
      ERRORS: N, I

      4. Insert line
      Inserts a new line containing X at Y.
      ERRORS: N, I
   
   5. Clear file
   Clears all lines in the current file.
   ERRORS: N

5. Loops

   1. Loop through each line
   Starts a loop for each line in the file.
   ERRORS: N

   2. Stop loop
   Stops a specific loop.
   ERRORS: O

6. Advanced

   1. Set default cursor position
   Sets the default index of the cursor when loading a new file.
   (Could cause an I error if the default position is out of bounds. Might introduce clamping if it's an issue)

   2. Reset default cursor position
   Resets the default index of the cursor to 0.

**Expressions:**

1. File

   1. Current file name
   Returns the name of the current file on disk.
   ERRORS: N, D

   2. Current file path
   Returns the path of the current file on disk.
   ERRORS: N, D

   3. Set text from file
   Loads new text from a file. Returns an empty string.
   ERRORS: F

   4. Set text from string
   Loads new text from a string. Returns an empty string.

   5. Close
   Closes the current file/text. Returns an empty string.
   ERRORS: N

   6. Save
   Saves the current file. Returns an empty string.
   ERRORS: N, D

   7. Save as
   Saves the current text to a file. Returns an empty string.
   ERRORS: F, N

2. Lines

   1. Current line
   Returns the current line.
   ERRORS: N

   2. Line by index
   Returns a specific line.
   ERRORS: N, I

   3. Set current line
   Sets the current line. Returns 0.

3. Editing

   1. Replace

      1. Replace word
      Replaces a word in the current line with X. Returns an empty string.
      ERRORS: N, W
   
      2. Replace word by index
      Replaces a word in a specific line with X. Returns an empty string.
      ERRORS: N, I, W

      3. Replace line
      Clears the current line, and replaces it with X. Returns an empty string.
      ERRORS: N

      4. Replace line by index
      Clears a specific line, and replaces it with X. Returns an empty string.
      ERRORS: N, I

   2. Add

      1. Add word
      Adds X to the end of the current line. Retuns an empty string.
      ERRORS: N

      2. Add word by index
      Adds X to the end of a specific line. Retuns an empty string.
      ERRORS: N, I

      3. Add line
      Adds a new line containing X at the end of the file. Retuns an empty string.
      ERRORS: N

   3. Subtract

      1. Subtract word
      Removes X from the current line. Retuns an empty string.
      ERRORS: N, W

      2. Subtract word by index
      Removes X from a specific line. Retuns an empty string.
      ERRORS: N, I, W

      3. Subtract line
      Removes the current line. Retuns an empty string.
      ERRORS: N

      4. Subtract line by index
      Removes a specific line. Retuns an empty string.
      ERRORS: N, I

   4. Insert

      1. Insert word
      Inserts X into the current line at Y. Retuns an empty string.
      ERRORS: N, I

      2. Insert word by index
      Inserts X into a specific line at Y. Retuns an empty string.
      ERRORS: N, I

      3. Insert line
      Inserts a new line containing X at Y. Retuns an empty string.
      ERRORS: N, I

5. Search

   1. Number of search results
   Returns the number of search results.
   ERRORS: S

   2. Search result by index
   Returns the search result by index.
   ERRORS: S, I

6. Number of filters
Returns the number of search filters.
ERRORS: E

7. Loop index
Returns the loop index of line loops.
ERRORS: O

**ERRORS:**
F = Filepath is invalid, or doesn't exist.
N = No file is loaded.
D = File does not exist on disk.
L = No following lines.
P = No preceding lines.
S = No search was performed.
I = Index is out of bounds.
T = Filter was not found.
E = No filters are set.
R = No results are found.
W = Word or phrase was not found.
O = Loop of that name was not started.