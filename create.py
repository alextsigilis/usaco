#!/usr/bin/env python3

import sys
import os
import shutil
import re

def main():
    if len(sys.argv) != 4:
        print("Usage: python create.py <task> <chapter> <section>")
        return
    
    task = sys.argv[1]
    chapter = int(sys.argv[2])
    section = int(sys.argv[3])
    
    # Create directory path
    directory = f"chapter-{chapter}/section-{section}/{task}"
    
    # Create the directory structure
    os.makedirs(directory, exist_ok=True)
    
    # Create the .c file with template content
    c_file_path = os.path.join(directory, f"{task}.c")
    with open(c_file_path, 'w') as c_file:
        with open('templates/c', 'r') as template_file:
            template_content = template_file.read()
            # Replace {task} with the actual task name
            instantiated_content = re.sub(r'\{task\}', task, template_content)
            c_file.write(instantiated_content)
    
    # Create empty .in and .out files
    in_file_path = os.path.join(directory, f"{task}.in")
    out_file_path = os.path.join(directory, f"{task}.out")
    
    with open(in_file_path, 'w') as in_file:
        pass  # Create empty file
    
    with open(out_file_path, 'w') as out_file:
        pass  # Create empty file

if __name__ == "__main__":
    main()
