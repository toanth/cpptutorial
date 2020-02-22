import subprocess as sp
from pathlib import Path
import sys


def find_files(ending='.tex'):
    base = Path('.')
    return list(filter(lambda x : x.is_file(), base.glob('**/*' + ending)))

def comment(data, begin):
    return data.find("\n", begin)

def curly_find(data, begin):
    curly_found = 0
    while begin < len(data):
        #print("data:", data[begin], begin)
        if data[begin] == '{':
            curly_found += 1
        elif data[begin] == '}':
            curly_found -= 1
            if curly_found == 0:
                return begin
        begin += 1
    print("not found, exiting", file=sys.stderr)
    return -1

def end_find(data, begin):
    return data.find(r"\end{c++code}", begin) - 1

PROCESSABLES = ((r'\ignoreLine{}', comment), \
    #(r'\mintedstring{', curly_find), (r'\cppstring{', curly_find), \
    #(r'\cppcode{', curly_find), \
    (r'\begin{c++code}', end_find))

def lex(data):
    def reset():
        return [0 for i in range(len(PROCESSABLES))]
    indices = reset()
    textptr = 0
    while textptr < len(data):
        #print(data[textptr], indices) 
        for i in range(len(indices)):
            try:
                if data[textptr] == PROCESSABLES[i][0][indices[i]]:
                    indices[i] += 1
                    if indices[i] == len(PROCESSABLES[i][0]):
                        old = textptr
                        textptr = PROCESSABLES[i][1](data, textptr)
                        if textptr == -1:
                            print("extra exit")
                            return
                        print(data[old + 1:textptr])
                        indices = reset()
                else:
                    indices[i] = 0
            except IndexError:
                print(data[textptr], i, indices, PROCESSABLES[i][0], file = sys.stderr)
        textptr += 1
    

def parse_files(filepath):
    with open(filepath) as f:
        print("file:", filepath)
        lex(f.read())

for f in find_files():
    parse_files(f)
