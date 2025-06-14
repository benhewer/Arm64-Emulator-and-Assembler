from flask import Flask, request, Response, render_template
import time
from queue import Queue


app = Flask(__name__)
q = Queue()


@app.route("/")
def index():
    return render_template("index.html")


@app.route("/data", methods=["POST"])
def receive_data():
    q.put((float(request.form["latitude"]), float(request.form["longitude"])))
    print(request.form)
    return "OK", 200


@app.route("/stream")
def stream():
    def event_stream():
        while True:
            time.sleep(0.1)
            if not q.empty():
                latitude, longitude = q.get()
                yield f"data: 📌: {latitude}°, {longitude}°\n\n"

    return Response(event_stream(), mimetype="text/event-stream")


app.run(debug=True)
