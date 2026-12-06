import os
import subprocess
import tempfile
from flask import Flask, request, jsonify, send_from_directory

app = Flask(__name__, static_folder='.')

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
COMPILER_PATH = os.path.join(BASE_DIR, '..', 'compiler.exe')

def parse_compiler_output(raw_text):
    sections = {
        "tokens": "",
        "ast": "",
        "symbol_table": "",
        "tac": "",
        "output": "",
        "errors": ""
    }
    markers = {
        "---tokens---": "tokens",
        "---ast---": "ast",
        "---symbol table---": "symbol_table",
        "---tac---": "tac",
        "---output---": "output",
        "---errors---": "errors"
    }

    current_key = None
    for line in raw_text.splitlines():
        stripped = line.strip()
        if stripped in markers:
            current_key = markers[stripped]
        elif current_key is not None:
            sections[current_key] += line + "\n"

    return {k: v.strip() for k, v in sections.items()}

@app.route('/')
def index():
    return send_from_directory('.', 'index.html')

@app.route('/<path:filename>')
def static_files(filename):
    return send_from_directory('.', filename)

@app.route('/compile', methods=['POST'])
def compile_code():
    data = request.get_json()
    source_code = data.get('code', '')
    lang = data.get('lang', 'c')

    if not os.path.exists(COMPILER_PATH):
        return jsonify({
            "success": False,
            "errors": "compiler.exe not found! Run 'make' in D:\\sirius-compiler first."
        })

    with tempfile.NamedTemporaryFile(mode='w', suffix='.txt', delete=False, encoding='utf-8') as tmp:
        tmp.write(source_code)
        tmp_path = tmp.name

    try:
        result = subprocess.run(
            [COMPILER_PATH, tmp_path, lang],
            capture_output=True,
            text=True,
            timeout=5
        )

        parsed = parse_compiler_output(result.stdout)
        if result.stderr:
            parsed["errors"] = (parsed["errors"] + "\n" + result.stderr).strip()

        print("\n" + "=" * 50)
        print(f"COMPILATION REPORT ({lang.upper()})")
        print("=" * 50)
        print("\n--- TOKENS ---\n" + (parsed["tokens"] or "None"))
        print("\n--- AST ---\n" + (parsed["ast"] or "None"))
        print("\n--- SYMBOL TABLE ---\n" + (parsed["symbol_table"] or "None"))
        print("\n--- THREE-ADDRESS CODE (TAC) ---\n" + (parsed["tac"] or "None"))
        if parsed["errors"]:
            print("\n--- ERRORS ---\n" + parsed["errors"])
        print("=" * 50 + "\n")

        parsed["success"] = (result.returncode == 0 and not parsed["errors"])
        return jsonify(parsed)

    except subprocess.TimeoutExpired:
        return jsonify({
            "success": False,
            "errors": "Execution timed out (possible infinite loop)."
        })
    finally:
        if os.path.exists(tmp_path):
            os.remove(tmp_path)

if __name__ == '__main__':
    print("Sirius Compiler live at http://127.0.0.1:5000")
    app.run(debug=True, port=5000)
