import requests
import sqlite3

connection = sqlite3.connect("trivia.db")
cursor = connection.cursor()

response = requests.get("https://opentdb.com/api.php?amount=50&category=27&type=multiple")
data = response.json()

for question in data["results"]:
    question_data = (question["difficulty"], question["category"], question["question"], question["correct_answer"], question["incorrect_answers"][0], question["incorrect_answers"][1], question["incorrect_answers"][2])
    cursor.execute("INSERT INTO QUESTIONS VALUES (?, ?, ?, ?, ?, ?, ?)", question_data)

connection.commit()