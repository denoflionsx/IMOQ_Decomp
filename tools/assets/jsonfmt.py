"""JSON for the editable tree: a container stays on one line when it fits, so files read one record per line."""
import json

WIDTH = 120


def dumps(value, inline=None):
    """value as JSON ending in a newline. A list or object is written on one line when it fits in WIDTH columns
    or sits inline levels deep (records such as messages stay whole however long); otherwise each member gets a
    line of its own. Text is written as UTF-8, not \\u escapes."""
    def emit(item, level):
        flat = json.dumps(item, ensure_ascii=False)
        if not isinstance(item, (list, dict)) or not item or level == inline or level + len(flat) <= WIDTH:
            return flat
        indent = ' ' * (level + 1)
        if isinstance(item, dict):
            members = [f'{indent}{json.dumps(key, ensure_ascii=False)}: {emit(member, level + 1)}' for key, member in item.items()]
            return '{\n' + ',\n'.join(members) + '\n' + ' ' * level + '}'
        return '[\n' + ',\n'.join(indent + emit(member, level + 1) for member in item) + '\n' + ' ' * level + ']'
    return emit(value, 0) + '\n'
