import flask
from flask import request


app = flask.Flask(__name__)


@app.route('/', methods=['GET'])
def home():
    year = request.args['year']
    return 'hello world'

