from flask import Flask, request, jsonify
from flask_sqlalchemy import SQLAlchemy
import random

app = Flask(__name__)
app.config['SQLALCHEMY_DATABASE_URI'] = 'sqlite:///examgen.db'
app.config['SQLALCHEMY_TRACK_MODIFICATIONS'] = False

db = SQLAlchemy(app)

# --- Database Models ---
class Question(db.Model):
    id = db.Column(db.Integer, primary_key=True)
    subject = db.Column(db.String(50), nullable=False)
    topic = db.Column(db.String(100), nullable=False)
    question_text = db.Column(db.Text, nullable=False)
    difficulty = db.Column(db.String(20), nullable=False)  # Easy, Medium, Hard
    marks = db.Column(db.Integer, nullable=False)
    answer = db.Column(db.Text, nullable=True)

with app.app_context():
    db.create_all()

# --- API Endpoints ---

# 1. Add New Question
@app.route('/api/questions', methods=['POST'])
def add_question():
    data = request.json
    new_q = Question(
        subject=data['subject'],
        topic=data['topic'],
        question_text=data['question_text'],
        difficulty=data['difficulty'],
        marks=data['marks'],
        answer=data.get('answer', '')
    )
    db.session.add(new_q)
    db.session.commit()
    return jsonify({"message": "Question added successfully!"}), 201

# 2. Generate Question Paper
@app.route('/api/generate-paper', methods=['POST'])
def generate_paper():
    data = request.json
    subject = data.get('subject')
    target_marks = data.get('total_marks', 100)

    questions = Question.query.filter_by(subject=subject).all()
    random.shuffle(questions)

    selected_questions = []
    current_marks = 0

    for q in questions:
        if current_marks + q.marks <= target_marks:
            selected_questions.append({
                "id": q.id,
                "question": q.question_text,
                "difficulty": q.difficulty,
                "marks": q.marks,
                "topic": q.topic
            })
            current_marks += q.marks

    return jsonify({
        "subject": subject,
        "total_marks": current_marks,
        "questions": selected_questions
    })

# 3. Generate Assignment (Filter by Topic & Difficulty)
@app.route('/api/generate-assignment', methods=['POST'])
def generate_assignment():
    data = request.json
    subject = data.get('subject')
    topic = data.get('topic')
    count = data.get('count', 5)

    query = Question.query.filter_by(subject=subject)
    if topic:
        query = query.filter_by(topic=topic)

    questions = query.all()
    selected = random.sample(questions, min(len(questions), count))

    assignment = [{
        "id": q.id,
        "question": q.question_text,
        "marks": q.marks,
        "answer": q.answer
    } for q in selected]

    return jsonify({"subject": subject, "topic": topic, "assignment": assignment})

if __name__ == '__main__':
    app.run(debug=True)
