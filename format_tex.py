import subprocess as sp
from pathlib import Path
import sys
from sys import argv


def find_files(ending='.tex', base = Path(".")):
    return list(filter(lambda x : x.is_file(), base.glob('**/*' + ending)))

def comment(data, begin):
    return -1, data.find("\n", begin)

def multi_curly_find(data, begin, num):
    when_to_find = 1
    while when_to_find < num:
        tpl = curly_find(data, begin)
        if tpl[0] < 0: return tpl
        begin = tpl[1] + 1
        when_to_find += 1
    return curly_find(data, begin)

def curly_find(data, begin):
    curly_found = 0
    end = begin
    while end < len(data):
        #print("data:", data[end], end)
        if data[end] == '{':
            curly_found += 1
        elif data[end] == '}':
            curly_found -= 1
            if curly_found == 0:
                return begin + 1, end
        end += 1
    print("not found, exiting", file=sys.stderr)
    return -1, -1

def end_find(data, begin):
    ind = data.find(r"\end{c++code}", begin) - 1
    if ind < 0:
        return -1, -1
    return begin, ind

PROCESSABLES = (('\\ignoreLine{}', comment), \
    ('\\mintedstring{', lambda data, begin: multi_curly_find(data, begin, 2)), \
    ('\\cppcode{', curly_find), \
    ('\\begin{c++code}', end_find))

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
                        tpl = PROCESSABLES[i][1](data, textptr)
                        textptr = tpl[1] # always valid, if invalid will return before used
                        if tpl[0] < -0:
                            if tpl[1] < 0:
                                print("extra exit")
                                return
                        else:
                            yield tpl
                        indices = reset()
                else:
                    indices[i] = 0
            except IndexError:
                print(data[textptr], i, indices, PROCESSABLES[i][0], file = sys.stderr)
        textptr += 1
    

def parse_files(filepath, printing=False, status_printing=True):
    workdir = Path("/tmp/formatter")
    workdir.mkdir(parents=True,exist_ok=True)
    workfile = workdir / "file.cpp"
    with open(filepath) as f:
        print("file:", filepath)
        data = f.read()
        if len(data) == 0: return
        data += "\n" if data[-1] != "\n" else ""
        revised_data = data
        offset = 0
        for tpl in lex(data):
            single = data[tpl[0] : tpl[1]]
            output = sp.run(['./format_text.sh'], input=single, text=True, capture_output=True).stdout
            if printing: print(single == output)
            if single != output:
                if printing: print("single: \"([" + data[tpl[0] -30 : tpl[0]] + "])\"|\"([" + single + "])\"")
                if printing: print("output: \"([" + data[tpl[0] -30 : tpl[0]] + "])\"|\"([" + output + "])\"")
                if status_printing: print("modified in file:", filepath, file=sys.stderr)
                revised_data = revised_data[0 : (tpl[0] + offset)] + \
                    output + \
                    data[tpl[1] : -1]
                old_offset = offset
                offset += +(len(output) - len(single))
                if printing: print(len(single), len(output), offset)
                if printing: print("'", data[tpl[0] - 30: tpl[0] + 30], "'\n'", revised_data[tpl[0] - 30 + old_offset: tpl[0] + old_offset + 30], "'", sep="")
                if printing: print("====")
                if printing: print("'", data[tpl[1] - 30: tpl[1] + 30], "'\n'", revised_data[tpl[1] - 30 + offset:     tpl[1] + offset + 30], "'", sep="")

        if printing:
            for i in range(5): print('<')
        filepath.write_text(revised_data + ("\n" if revised_data[-1] != "\n" else ""))
        if printing:
            for i in range(5): print('>')


def main():
    if len(argv) > 1:
        for argument in argv[1:]:
            path = Path(argument)
            if path.is_file():
                parse_files(path)
            else:
                for f in find_files(base=path):
                    parse_files(f)
    else:
        for f in find_files():
            parse_files(f)

if __name__ == '__main__':
    main()
