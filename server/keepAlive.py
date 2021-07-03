import requests

try:
    r = requests.get('https://nowcasting-the-us-output-gap.herokuapp.com/tabularData/monthly')
    if r.status_code == requests.codes.ok:
        print("keepAlive ping status: ALIVE")
    else:
        print("keepAlive ping status: DISCONNECTED")
except Exception as e:
    print("keepAlive ping status: FAILURE")
    print(e)
