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
    q.put((float(request.form["gValue"]), float(request.form["latitude"]), float(request.form["longitude"]), int(request.form["gasStatus"])))
    print(request.form)
    return "OK", 200

@app.route("/stream")
def stream():
    def event_stream():
        while True:
            time.sleep(1)
            if not q.empty():
                g_value, latitude, longitude, gas_status = q.get()
                data_string = f"{g_value:.5f},{latitude},{longitude},{gas_status}"

                with open("data_string", "w+") as f:
                    f.write(data_string)

                yield f"data: {data_string}\n\n"

    return Response(event_stream(), mimetype="text/event-stream")


app.run(host = "0.0.0.0", debug=True)
