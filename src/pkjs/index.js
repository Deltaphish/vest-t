Pebble.addEventListener("ready",
    function(e) {
        console.log("Hello world! - Sent from your javascript application.");
    }
);

function success() {
    console.log("Message sent")
}

function failure(data) {
    console.log(JSON.stringify(data));
}

function url(lat, long) {
    return "/locations/by-coordinates?latitude=" + lat + "&longitude=" + long + "&radiusInMeters=1000&limit=5&offset=0&types=stoparea"
}

function get_stations(lat, long) {
    var request = new XMLHttpRequest();

    request.onload = function() {
        try {
            var json = JSON.parse(this.responseText);
            if(json['results'].length > 0) {
                Pebble.sendAppMessage({'Station': json['results'][0]["name"]}, success, failure);
            }
            console.log(JSON.stringify(json));
        } catch(err) {
            console.log("Error " + err);
        }
    }

    request.open('GET', "https://ext-api.vasttrafik.se/pr/v4" + url(lat, long));
    request.setRequestHeader("Authorization", "Bearer SOMETHIN HERE");
    request.send();
}

Pebble.addEventListener("appmessage", function(e) {
    console.log("Got a message: " + JSON.stringify(e));
    let loc = navigator.geolocation;
    loc.getCurrentPosition(function(pos) {
        console.log("Pos: " + JSON.stringify(pos));
        get_stations(pos['coords']['latitude'], pos['coords']['longitude'])
    })
})
