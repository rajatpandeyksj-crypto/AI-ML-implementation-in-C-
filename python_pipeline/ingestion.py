import pdfplumber

def extract_text_from_pdf(pdf_path: str) -> str:
    """Extract clean text content from input PDF syllabus or notes."""
    extracted_text = ""
    try:
        with pdfplumber.open(pdf_path) as pdf:
            for page in pdf.pages:
                text = page.extract_text()
                if text:
                    extracted_text += text + "\n"
    except Exception as e:
        print(f"[!] Warning reading PDF ({e}). Returning fallback text.")
    return extracted_text.strip()
