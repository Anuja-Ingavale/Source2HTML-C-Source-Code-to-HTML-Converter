# 🎨 Source2HTML – C Source Code to HTML Converter

## 📌 Project Overview

Source2HTML is a C-based application that converts C source code into an HTML document with syntax highlighting.

It uses a **state-event-based parsing approach** to identify different elements of C source code and generate corresponding HTML elements. CSS is used to apply styling, making the converted source code easier to read in a web browser.

## 🛠️ Tools and Technologies

- **Programming Language:** C
- **Web Technologies:** HTML, CSS
- **Compiler:** GCC
- **Concepts:** File Handling, State-Based Parsing, Event Handling, String Processing
- **Platform:** Linux

## ✨ Features

- Converts C source code into an HTML document.
- Uses state-event-based parsing.
- Identifies and highlights C keywords.
- Recognizes preprocessor directives.
- Identifies numeric constants and identifiers.
- Handles string literals and character constants.
- Recognizes single-line and multi-line comments.
- Identifies special characters and symbols.
- Applies syntax highlighting using HTML and CSS.
- Generates a formatted HTML output file.

## 📂 Project Structure

```text
s2html/
│
├── s2html_main.c
├── s2html_event.c
├── s2html_event.h
├── s2html_conv.c
├── s2html_conv.h
│
├── styles.css
├── tags
├── test.c
│
├── test.c.html
├── s2html_conv.c.html
├── Source2html_doc.pdf
└── a.out
```

### File Description

| File | Description |
|---|---|
| `s2html_main.c` | Main program that controls the conversion process. |
| `s2html_event.c` | Implements source-code scanning and event generation. |
| `s2html_event.h` | Contains event-related declarations. |
| `s2html_conv.c` | Converts generated events into HTML elements. |
| `s2html_conv.h` | Contains HTML conversion declarations. |
| `styles.css` | Defines styling for the generated HTML output. |
| `tags` | Tag-related project data. |
| `test.c` | Sample C source file used for testing. |
| `test.c.html` | Generated HTML output for the test program. |
| `Source2html_doc.pdf` | Project documentation. |

## ⚙️ Working Principle

The project follows a state-event-based approach to convert C source code into HTML.

### 🔹 Conversion Process

1. Read the input C source file.
2. Analyze the source code character by character.
3. Identify different source-code elements using parser states.
4. Generate events for recognized elements.
5. Identify keywords, preprocessor directives, comments, strings, constants, and special characters.
6. Pass the generated events to the HTML conversion module.
7. Convert events into corresponding HTML elements.
8. Apply CSS styling.
9. Generate the final HTML document.

## 🔍 Source Code Recognition

| Element | Examples |
|---|---|
| Keywords | `int`, `char`, `return`, `if` |
| Preprocessor Directives | `#include`, `#define` |
| Identifiers | `main`, `count`, `value` |
| Numeric Constants | `10`, `25`, `12.5` |
| String Literals | `"Hello World"` |
| Character Constants | `'A'`, `'\n'` |
| Comments | `// comment`, `/* comment */` |
| Special Characters | `{`, `}`, `;`, `(`, `)` |
| Operators | `+`, `-`, `=`, `==` |

## 🧪 Sample Input Program

The following `test.c` program is used to demonstrate the conversion and syntax highlighting.

**File: `test.c`**

```c
#include <stdio.h>

int main()
{
    int a = 10;
    float b = 12.5;
    char ch = 'A';

    // Check the value
    if (a > 5)
    {
        printf("Value: %d\n", a);
        a += 5;
    }

    return 0;
}
```

## 💻 Compilation and Execution

**1. Compile the source files:**

```bash
gcc s2html_main.c s2html_event.c s2html_conv.c -o a.out
```

**2. Run the converter:**

```bash
./a.out test.c
```

**Expected terminal message:**

```text
Output file test.c.html generated
```

**3. View the converted HTML file in your browser:**

```bash
explorer.exe test.c.html
```

This opens the generated HTML file in your default Windows browser when running through WSL.

## 🖥️ Project Output

The following screenshot shows the generated HTML file opened in a browser with syntax highlighting.

<img width="506" height="366" alt="Screenshot 2026-12-04 213745" src="https://github.com/user-attachments/assets/c7bb8453-247b-4e8f-9762-a009240a7b50" />


## ⚡ Challenges and Key Learnings

### Challenges

- Designing a state-event-based parsing approach.
- Identifying different elements of C source code.
- Handling strings, character constants, and escape sequences.
- Recognizing single-line and multi-line comments.
- Generating appropriate HTML elements.
- Applying CSS styling to the generated output.

### Key Learnings

- Understanding state-based parsing and event generation.
- Improving C programming and file-handling skills.
- Learning how source code can be converted into HTML.
- Understanding the integration of C, HTML, and CSS.
- Developing structured code using multiple source and header files.
- Improving debugging and problem-solving skills.

## 🚀 Future Enhancements

- Extend support to additional programming languages.
- Improve syntax highlighting for more language constructs.
- Enhance the generated HTML layout.
- Add customizable themes and styling options.
- Improve handling of complex source-code patterns.

## 👩‍💻 Developed By

**Anuja Ingavale**

Electronics and Telecommunication Engineering

[GitHub Profile](https://github.com/Anuja-Ingavale)
