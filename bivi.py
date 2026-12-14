
import sys
import re


def create_token(id, token_type, token_value):
    return {"id": id, "node_type": "token", "type": token_type, "value": token_value}


def create_nterm(id, nterm_type, nodes):
    return {"id": id, "node_type": "nterm", "type": nterm_type, "nodes": nodes}


def print_parse_tree(root):
    print("digraph {")
    print_parse_node(root)
    print("}")


def print_parse_node(node):
    if node["node_type"] == "token":
        if node["value"]:
            label_str = f"{node['type']} [{node['value']}]"
        else:
            label_str = node["type"]

        label_str = label_str.replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")
        label_str = label_str.replace("\\", "\\\\").replace('"', '\\"')
        print(f'{node["id"]} [label="{label_str}"];')

    elif node["node_type"] == "nterm":
        print(f'{node["id"]} [label="{node["type"]}"];')
        for child in node["nodes"]:
            print_parse_node(child)
            print(f'{node["id"]} -> {child["id"]};')


def is_nterm_reduce_string(line):
    return line.lstrip().startswith("$")


if len(sys.argv) != 2:
    print("Program usage: python bivi.py <bison debug info file>.")
    sys.exit(1)


with open(sys.argv[1], encoding="utf-8", newline="") as file:
    lines = file.read().split("\n")


stack = []
i = 0

while i < len(lines):
    line = lines[i]

    if line.startswith("Shifting"):
        token_line = i
        while i + 1 < len(lines) and not re.fullmatch(r"Entering state \d+", lines[i + 1]):
            i += 1
            line += "\n" + lines[i]
        match = re.fullmatch(r"Shifting token (\S+)(?: \((.*)\))?", line, re.DOTALL)

        if match:
            token_name = match.group(1)
            token_info = match.group(2) or ""

            if ": " in token_info:
                value = token_info.split(": ", 1)[1]
            else:
                value = token_info

            if value.startswith('"') and value.endswith('"'):
                value = value[1:-1]
            stack.append(create_token(token_line, token_name, value))

    elif line.startswith("Reducing"):
        i += 1
        nterm_rule_size = 0

        while i < len(lines) and not lines[i].startswith("->"):
            if is_nterm_reduce_string(lines[i]):
                nterm_rule_size += 1
            i += 1

        if i < len(lines):
            components = lines[i].split()
            nterm_name = components[4]

            nterm_body = []
            if nterm_rule_size:
                nterm_body = stack[-nterm_rule_size:]
                stack = stack[:-nterm_rule_size]

            stack.append(create_nterm(i, nterm_name, nterm_body))

    elif line.startswith("error: "):
        print(line, file=sys.stderr)

    elif re.match(r"^(?:\d+: )?syntax error\b", line):
        print(line, file=sys.stderr)
        stack.append(create_token(i, "SYNTAX ERROR", line))
        stack = [create_nterm(i + 1, "SYNTAX ERROR IN PROGRAM", stack)]
        break

    i += 1


if not stack:
    print("Ошибка: дерево разбора пустое.")
    sys.exit(1)

print_parse_tree(stack[-1])
