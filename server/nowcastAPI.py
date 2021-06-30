import flask
from flask import request


app = flask.Flask(__name__)

@app.route('/gap', methods=['GET'])
def mainData():
    return 'hello world'

