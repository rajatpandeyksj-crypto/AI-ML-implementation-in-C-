import subprocess
from jinja2 import Template

LATEX_TEMPLATE = r"""
\documentclass[11pt]{article}
\usepackage[margin=1in]{geometry}
\usepackage{enumitem}
\usepackage{amsmath}

\begin{document}

\begin{center}
    {\Large \textbf{\MakeUppercase{ {{ institution }} }}} \\
    \vspace{2mm}
    {\large \textbf{ {{ subject }} - EXAMINATION PAPER}} \\
    \vspace{1mm}
    \textbf{Total Marks:} {{ total_marks }} \hfill \textbf{Time Allowed:} 2 Hours
\end{center}
\hrule
\vspace{5mm}

\section*{Instructions}
\begin{itemize}[noitemsep]
    \item Answer all questions in the sequence provided.
    \item Figures to the right indicate full marks.
\end{itemize}
\vspace{3mm}

\section*{Questions}
\begin{enumerate}
{% for q in questions %}
    \item \textbf{[{{ q.marks }} Marks]} {{ q.question_text }}
    \hfill \textit{({{ q.bloom_level }} - {{ q.difficulty }})}
    \vspace{3mm}
{% endfor %}
\end{enumerate}

\end{document}
"""

def render_latex_to_pdf(questions: list[dict], subject: str, total_marks: int, output_pdf: str = "exam_paper.pdf"):
    template = Template(LATEX_TEMPLATE)
    rendered_tex = template.render(
        institution="Department of Computer Science & Engineering",
        subject=subject,
        total_marks=total_marks,
        questions=questions
    )

    tex_filename = "data/output_exam.tex"
    with open(tex_filename, "w") as f:
        f.write(rendered_tex)

    print(f"[+] LaTeX source generated at: {tex_filename}")
    
    try:
        subprocess.run(["pdflatex", "-output-directory=data", tex_filename], check=True, stdout=subprocess.DEVNULL)
        print(f"[+] PDF compiled successfully: data/output_exam.pdf")
    except Exception:
        print("[!] pdflatex binary not found locally. LaTeX source generated successfully.")
