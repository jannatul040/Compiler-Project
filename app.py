
from flask import Flask, request, jsonify, send_from_directory
import os
import subprocess
import tempfile
import shutil

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
FRONTEND_DIR = os.path.join(BASE_DIR, "frontend")

COMPILERS = {
    "c": {
        "name": "C",
        "directory": os.path.join(BASE_DIR, "compiler"),
        "executable": os.path.join(BASE_DIR, "compiler", "compiler.exe")
    },

    "cpp": {
        "name": "C++",
        "directory": os.path.join(BASE_DIR, "compiler", "cpp"),
        "executable": os.path.join(BASE_DIR, "compiler", "cpp", "compiler_cpp.exe")
    },

    "java": {
        "name": "Java",
        "directory": os.path.join(BASE_DIR, "compiler", "java"),
        "executable": os.path.join(BASE_DIR, "compiler", "java", "compiler_java.exe")
    }
}

app = Flask(__name__)


@app.route("/")
def home():
    return send_from_directory(FRONTEND_DIR, "index.html")


@app.route("/<path:filename>")
def frontend_files(filename):
    return send_from_directory(FRONTEND_DIR, filename)



def execute_program(code, language):
    """Compile and run locally after the MiniCompiler phases succeed."""
    tool = {"c": "gcc", "cpp": "g++", "java": "javac"}[language]
    tool_path = shutil.which(tool)
    if not tool_path:
        return {
            "executed": False,
            "run_output": "",
            "run_errors": f"{tool} was not found. Install a C/C++/Java toolchain and add it to PATH."
        }

    with tempfile.TemporaryDirectory(prefix="mini_compiler_run_") as run_dir:
        if language == "c":
            source_name = "program.c"
            executable = os.path.join(run_dir, "program.exe" if os.name == "nt" else "program")
            # The C MiniCompiler grammar uses print(expression); for numeric output.
            # Map that teaching-language construct to standard C output for execution.
            source = '#include <stdio.h>\n#define print(value) printf("%g\\n", (double)(value))\n' + code
            source_path = os.path.join(run_dir, source_name)
            with open(source_path, "w", encoding="utf-8", newline="\n") as f:
                f.write(source)
            build = subprocess.run(
                [tool_path, source_path, "-o", executable],
                cwd=run_dir, capture_output=True, text=True,
                timeout=15, encoding="utf-8", errors="replace"
            )
            if build.returncode != 0:
                return {"executed": False, "run_output": "", "run_errors": build.stderr or build.stdout or "Native C compilation failed."}
            run_cmd = [executable]

        elif language == "cpp":
            source_path = os.path.join(run_dir, "program.cpp")
            executable = os.path.join(run_dir, "program.exe" if os.name == "nt" else "program")
            with open(source_path, "w", encoding="utf-8", newline="\n") as f:
                f.write(code)
            build = subprocess.run(
                [tool_path, source_path, "-o", executable],
                cwd=run_dir, capture_output=True, text=True,
                timeout=15, encoding="utf-8", errors="replace"
            )
            if build.returncode != 0:
                return {"executed": False, "run_output": "", "run_errors": build.stderr or build.stdout or "Native C++ compilation failed."}
            run_cmd = [executable]

        else:
            # The Java compiler requires the source filename to match public class Main.
            source_path = os.path.join(run_dir, "Main.java")
            with open(source_path, "w", encoding="utf-8", newline="\n") as f:
                f.write(code)
            build = subprocess.run(
                [tool_path, source_path], cwd=run_dir,
                capture_output=True, text=True, timeout=15,
                encoding="utf-8", errors="replace"
            )
            if build.returncode != 0:
                return {"executed": False, "run_output": "", "run_errors": build.stderr or build.stdout or "Java compilation failed."}
            java_path = shutil.which("java")
            if not java_path:
                return {"executed": False, "run_output": "", "run_errors": "java runtime was not found. Install a JDK and add its bin folder to PATH."}
            run_cmd = [java_path, "-cp", run_dir, "Main"]

        try:
            run = subprocess.run(
                run_cmd, cwd=run_dir, capture_output=True, text=True,
                timeout=5, encoding="utf-8", errors="replace"
            )
        except subprocess.TimeoutExpired:
            return {"executed": False, "run_output": "", "run_errors": "Program execution timed out (5 seconds)."}

        if run.returncode != 0:
            return {"executed": False, "run_output": run.stdout or "", "run_errors": run.stderr or f"Program exited with code {run.returncode}."}
        return {"executed": True, "run_output": run.stdout or "Program finished successfully (no output).", "run_errors": run.stderr or ""}


@app.route("/compile", methods=["POST"])
def compile_code():

    data = request.get_json(silent=True) or {}

    code = data.get("code", "")
    language = str(data.get("language", "c")).lower().strip()

    if not code.strip():
        return jsonify({
            "success": False,
            "message": "Please write some code first."
        })

    if language not in COMPILERS:
        return jsonify({
            "success": False,
            "message": "Unsupported language."
        })

    compiler = COMPILERS[language]
    compiler_exe = compiler["executable"]
    compiler_dir = compiler["directory"]

    if not os.path.isfile(compiler_exe):
        return jsonify({
            "success": False,
            "message": (
                compiler["name"] +
                " compiler executable not found. "
                "Please build " +
                os.path.basename(compiler_exe) +
                " first."
            )
        })

    temp_path = None

    try:

        with tempfile.NamedTemporaryFile(
            mode="w",
            suffix=".mc",
            encoding="utf-8",
            newline="\n",
            delete=False
        ) as temp_file:

            temp_file.write(code)
            temp_path = temp_file.name

        result = subprocess.run(
            [compiler_exe, temp_path],
            cwd=compiler_dir,
            capture_output=True,
            text=True,
            timeout=15,
            encoding="utf-8",
            errors="replace"
        )

        output = result.stdout or ""
        errors = result.stderr or ""

        phase_success = (
            result.returncode == 0
            and "COMPILATION SUCCESSFUL!" in output
        )
        execution = execute_program(code, language) if phase_success else {
            "executed": False,
            "run_output": "",
            "run_errors": "Program was not executed because one or more compiler phases failed."
        }

        return jsonify({
            "success": phase_success,
            "language": language,
            "output": output,
            "errors": errors,
            "returncode": result.returncode,
            **execution
        })

    except subprocess.TimeoutExpired:

        return jsonify({
            "success": False,
            "language": language,
            "message": "Compilation timed out."
        })

    except Exception as error:

        return jsonify({
            "success": False,
            "language": language,
            "message": str(error)
        })

    finally:

        if temp_path and os.path.exists(temp_path):
            os.remove(temp_path)


if __name__ == "__main__":
    app.run(debug=True)
