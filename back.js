async function findRoute() {

    const source =
        document.getElementById("source").value;

    const destination =
        document.getElementById("destination").value;

    const routeBox =
        document.getElementById("route");

    if(source === destination){
        routeBox.innerHTML =
            "⚠️ Source and Destination cannot be same.";
        return;
    }

    routeBox.innerHTML =
        "⏳ Calculating best route...";

    try{

        const response = await fetch(
            `http://localhost:8080/route?source=${encodeURIComponent(source)}&destination=${encodeURIComponent(destination)}`
        );

        const data = await response.json();

        if(data.error){
            routeBox.innerHTML =
                `❌ ${data.error}`;
            return;
        }

        routeBox.innerHTML = `
            <div style="font-size:22px;">
                🛣️ Route:
                <br><br>
                ${data.path.join(" ➜ ")}
                <br><br>
                📏 Distance:
                ${data.distance} km
                <br><br>
                ⏱️ Estimated Time:
                ${Math.floor(data.distance / 60)} hrs
                ${(data.distance % 60)} mins
                <br><br>
                ✨ Route Optimized Using Dijkstra Algorithm
            </div>
        `;

    }
    catch(error){

        routeBox.innerHTML = `
            ❌ Cannot connect to C++ server.
            <br><br>
            Make sure server.exe is running.
        `;

        console.error(error);
    }
}