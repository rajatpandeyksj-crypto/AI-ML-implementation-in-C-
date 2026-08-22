import os
import json
from google import genai
from google.genai import types
from pydantic import BaseModel, Field

class QuestionSchema(BaseModel):
    id: str = Field(description="Unique question identifier (e.g., Q1)")
    type: str = Field(description="MCQ, Short, or Numerical")
    question_text: str = Field(description="The question prompt")
    marks: int = Field(description="Marks allocated (1, 2, 5, or 10)")
    difficulty: str = Field(description="Easy, Medium, or Hard")
    bloom_level: str = Field(description="Remember, Understand, Apply, Analyze")

class QuestionPoolSchema(BaseModel):
    questions: list[QuestionSchema]

def generate_candidate_questions(syllabus_text: str, total_marks: int) -> list[dict]:
    api_key = os.environ.get("GEMINI_API_KEY", "")
    client = genai.Client(api_key=api_key)

    prompt = f"""
    You are an expert educational examiner. Based on the following syllabus content, 
    generate a comprehensive candidate pool of questions totaling AT LEAST {total_marks * 2} marks.
    Ensure a mix of 1-mark MCQs, 2-mark short questions, and 5/10-mark analytical questions.

    SYLLABUS CONTENT:
    {syllabus_text[:4000]}
    """

    response = client.models.generate_content(
        model='gemini-2.5-flash',
        contents=prompt,
        config=types.GenerateContentConfig(
            response_mime_type="application/json",
            response_schema=QuestionPoolSchema,
            temperature=0.2,
        ),
    )

    data = json.loads(response.text)
    return data.get("questions", [])
