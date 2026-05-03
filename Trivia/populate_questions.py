import requests
import sqlite3
import html
import sys

db_name = sys.argv[1] # get the db path passed as a command line argument
connection = sqlite3.connect(db_name) # connecting to the db
cursor = connection.cursor() # we communicate through the cursor

response = requests.get("https://opentdb.com/api.php?amount=50&category=27&type=multiple") # fetching the data from the API

data = response.json() # parse the response as json into a python dictionary

for question in data["results"]:
    question_data = (
        html.unescape(question["difficulty"]), # decode html representation of characters back to their original characters (eg &quot; = ")
        html.unescape(question["category"]),
        html.unescape(question["question"]),
        html.unescape(question["correct_answer"]),
        html.unescape(question["incorrect_answers"][0]),
        html.unescape(question["incorrect_answers"][1]),
        html.unescape(question["incorrect_answers"][2])
    )
    # insert the question into the DB
    cursor.execute("INSERT INTO QUESTIONS (DIFFICULTY, CATEGORY, QUESTION, CORRECT_ANSWER, INCORRECT_ANSWER1, INCORRECT_ANSWER2, INCORRECT_ANSWER3) VALUES (?, ?, ?, ?, ?, ?, ?)", question_data)

connection.commit() #saving the changes to the db