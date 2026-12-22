from ast import parse
import os
import sys
import math
import signal
import tempfile
import subprocess

from fractions import Fraction


class Pipes:
    r_interactor = None
    w_interactor = None
    r_solution = None
    w_solution = None

    def __init__(self, r_interactor, w_interactor, r_solution, w_solution):
        self.r_interactor = r_interactor
        self.w_interactor = w_interactor
        self.r_solution = r_solution
        self.w_solution = w_solution


def output_to_fraction(output_str):
    if not output_str:
        return 100
    if isinstance(output_str, bytes):
        output_str = output_str.decode('utf-8')
    try:
        frac = Fraction(output_str)
        return math.ceil(frac.numerator / frac.denominator)
    except ValueError | ZeroDivisionError | TypeError:
        pass
    print(f"Otrzymano niepoprawny wynik od interaktora: {output_str}")
    sys.exit(1)


def parse_result(program_exit_code, interactor_exit_code, interactor_out):
    if interactor_exit_code != 0 and interactor_exit_code != signal.SIGPIPE:
        return f"Interaktor zakończył się z błędem (kod {interactor_exit_code})", False
    if program_exit_code != 0 and program_exit_code != signal.SIGPIPE:
        return f"Program zakończył się z błędem (kod {program_exit_code})", False
    if len(interactor_out) == 0:
        return "Interaktor nie zakończył się poprawnie (brak wyniku)", False
    if interactor_exit_code == signal.SIGPIPE:
        return "Rozwiązanie za mało wypisało (WA)", False
    if interactor_out[0].strip() == "OK":
        comment = interactor_out[1].strip()
        if comment == "":
            comment = "brak"
        points = output_to_fraction(interactor_out[2])
        return f"Wynik: {points}\nKomentarz: {comment}", True
    else:
        comment = interactor_out[1].strip()
        if comment == "":
            comment = "brak"
        return f"Niepoprawny wynik (WA)\nKomentarz: {comment}", False


def main():
    if len(sys.argv) < 4:
        print("Użycie: python3 run.py [liczba procesow] [interaktor] [rozwiazanie] [test]")
        sys.exit(1)

    num_processes = int(sys.argv[1])
    interactor = os.path.abspath(sys.argv[2])
    sol = os.path.abspath(sys.argv[3])
    test = os.path.abspath(sys.argv[4])

    pipes = []
    for _ in range(num_processes):
        r1, w1 = os.pipe()
        r2, w2 = os.pipe()
        for fd in (r1, w1, r2, w2):
            os.set_inheritable(fd, True)
        pipes.append(Pipes(r1, w2, r2, w1))

    interactor_args = [str(num_processes)]
    for pipe in pipes:
        interactor_args.extend([str(pipe.r_interactor), str(pipe.w_interactor)])

    interactor_fds = []
    for pipe in pipes:
        interactor_fds.extend([pipe.r_interactor, pipe.w_interactor])

    res_file = tempfile.mktemp()
    with open(res_file, 'wb') as resf, open(test, 'rb') as inf:
        processes = []
        interactor = subprocess.Popen(' '.join([interactor] + interactor_args), shell=True,
                                      stdin=inf, stdout=resf, pass_fds=interactor_fds, close_fds=True)
        for i in range(len(pipes)):
            pipe = pipes[i]
            processes.append(subprocess.Popen(' '.join([sol, str(i)]), stdin=pipe.r_solution, stdout=pipe.w_solution, shell=True,
                                              pass_fds=[pipe.r_solution, pipe.w_solution], close_fds=True)
                            )

        for pipe in pipes:
            for fd in (pipe.r_solution, pipe.w_solution, pipe.r_interactor, pipe.w_interactor):
                os.close(fd)

        for process in processes:
            process.wait()
        interactor.wait()

    interactor_out = []
    with open(res_file, "r") as f:
        interactor_out = f.readlines()
    while len(interactor_out) < 3:
        interactor_out.append("")

    interactor_exit_code = interactor.returncode
    program_exit_code = 0
    for process in processes:
        if process.returncode != 0:
            if process.returncode == -13:
                program_exit_code = signal.SIGPIPE
            else:
                program_exit_code = process.returncode
            break

    result, success = parse_result(program_exit_code, interactor_exit_code, interactor_out)
    print(result)
    os.remove(res_file)
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()
