import requests
import sqlite3
import html
import sys

db_name = sys.argv[1]
connection = sqlite3.connect(db_name)
cursor = connection.cursor()

response = requests.get("https://opentdb.com/api.php?amount=50&category=27&type=multiple")

data = response.json()

for question in data["results"]:
    question_data = (
        html.unescape(question["difficulty"]),
        html.unescape(question["category"]),
        html.unescape(question["question"]),
        html.unescape(question["correct_answer"]),
        html.unescape(question["incorrect_answers"][0]),
        html.unescape(question["incorrect_answers"][1]),
        html.unescape(question["incorrect_answers"][2])
    )
    cursor.execute("INSERT INTO QUESTIONS (DIFFICULTY, CATEGORY, QUESTION, CORRECT_ANSWER, INCORRECT_ANSWER1, INCORRECT_ANSWER2, INCORRECT_ANSWER3) VALUES (?, ?, ?, ?, ?, ?, ?)", question_data)

connection.commit()