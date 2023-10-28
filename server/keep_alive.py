import requests

try:
    r = requests.get('https://nowcasting-the-us-output-gap.herokuapp.com/health-check')
    if r.status_code == requests.codes.ok:
        print("keep_alive request status: ALIVE")
    else:
        print("keep_alive request status: DISCONNECTED")
except Exception as e:
    print(f"keep_alive request status: FAILURE: {e}")
