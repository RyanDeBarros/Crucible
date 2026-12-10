import argparse
import json
import sys
from contextlib import contextmanager
from io import StringIO
from pathlib import Path


qt_translate: str


def parse_args():
    parser = argparse.ArgumentParser(description="Generate C++ localization strings from JSON.")

    parser.add_argument("input", type=Path, help="Input JSON file")
    parser.add_argument("output", type=Path, help="Output C++ header")
    parser.add_argument("--namespace", default="en", help="C++ namespace (default: en)")
    parser.add_argument("--qt-translate", help="Qt translation context (default: no context)")

    return parser.parse_args()

def write_tab(canvas: StringIO, tabs: int) -> StringIO:
    canvas.write(' ' * 4 * tabs)
    return canvas


def write_line(canvas: StringIO, tabs: int, line: str):
    write_tab(canvas, tabs).write(line + '\n')


@contextmanager
def indent(tabs: int):
    yield tabs + 1


@contextmanager
def write_block(canvas: StringIO, header: str, footer: str, tabs: int):
    write_line(canvas, tabs, header)
    write_line(canvas, tabs, '{')

    try:
        with indent(tabs) as inner_tabs:
            yield inner_tabs
    finally:
        write_line(canvas, tabs, '}' + footer)


@contextmanager
def write_namespace(canvas: StringIO, namespace: str, tabs: int):
    with write_block(canvas, f"namespace {namespace}", '', tabs) as inner_tabs:
        yield inner_tabs


@contextmanager
def write_struct(canvas: StringIO, struct: str, tabs: int):
    with write_block(canvas, "struct", f" {struct};", tabs) as inner_tabs:
        yield inner_tabs


def write_strings(canvas: StringIO, data: dict, in_struct: bool, tabs: int):
    struct_written = False
    for key, subdata in data.items():
        if type(subdata) is str:
            if struct_written:
                write_line(canvas, tabs, '')
                struct_written = False

            if qt_translate:
                write_line(canvas, tabs,
                           f"{"static" if in_struct else "inline"} QString {key}()"
                           f" {{ return QCoreApplication::translate(\"{qt_translate}\", {json.dumps(subdata)}); }}")
            else:
                write_line(canvas, tabs,
                           f"{"static" if in_struct else "inline"} const char* {key}()"
                           f" {{ return {json.dumps(subdata)}; }}")
        elif type(subdata) is dict:
            if struct_written:
                write_line(canvas, tabs, '')

            with write_struct(canvas, key, tabs) as inner_tabs:
                write_strings(canvas, subdata, True, inner_tabs)

            struct_written = True
        else:
            print(f"Unsupported subdata for key: {key}")
            sys.exit(1)


def main():
    global qt_translate

    args = parse_args()
    qt_translate = args.qt_translate

    with args.input.open('r', encoding="utf-8") as f:
        data = json.load(f)

    canvas = StringIO()
    tabs = 0
    write_line(canvas, tabs, "/// Generated file\n")
    write_line(canvas, tabs, "#pragma once\n")
    if qt_translate:
        write_line(canvas, tabs, "#include <QCoreApplication>\n")

    with write_namespace(canvas, args.namespace, tabs) as inner_tabs:
        write_strings(canvas, data, False, inner_tabs)

    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(canvas.getvalue(), encoding="utf-8")


if __name__ == "__main__":
    main()
