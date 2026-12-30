function Home () {
    document.getElementById("app").innerHTML = `<h2>Home</h2><br>
    <a href="/sign_in" data-link>Sign In</a><br>
    <a href="/sign_up" data-link>Sign Up</a>`;
}

function SignIn() {
    document.getElementById("app").innerHTML = `<h2>Sign In</h2><br>
    <form action="/signin" method="POST" id="get_files">
    <label for="username">Username:</label><br>
    <input type="username" id="username" name="username" required><br><br>
    <label for="password">Password:</label><br>
    <input type="password" id="password" name="password" required><br><br>
    <button type="submit">Sign In</button>
    </form>`;

    document.getElementById("get_files").addEventListener('submit', async (e) => {
        e.preventDefault();
        const form = e.target;
        const params = new URLSearchParams();
        try {
            params.append('username', document.getElementById("username").value);
            params.append('password', document.getElementById("password").value);

            const response = await fetch(form.action, {
                method: form.method,
                body: params,
            });

            if (!response.ok) throw new Error("Submission failed");

            navigateTo('/files');
        } catch (error) {
            console.error(error);
            alert("There was an error submitting the form.");
        }
    });
}

function SignUp () {
    document.getElementById("app").innerHTML = `<h2>Sign Up</h2><br>
    <form action="/signup" method="POST" id="get_files">
    <label for="username">Username:</label><br>
    <input type="username" id="username" name="username" required><br><br>
    <label for="password">Password:</label><br>
    <input type="password" id="password" name="password" required><br><br>
    <button type="submit">Sign Up</button>
    </form>`;

    document.getElementById("get_files").addEventListener('submit', async (e) => {
        e.preventDefault();
        const form = e.target;
        const params = new URLSearchParams();
        try {
            params.append('username', document.getElementById("username").value);
            params.append('password', document.getElementById("password").value);

            const response = await fetch(form.action, {
                method: form.method,
                body: params,
            });

            if (!response.ok) throw new Error("Submission failed");

            navigateTo('/files');
        } catch (error) {
            console.error(error);
            alert("There was an error submitting the form.");
        }
    });
}
async function Files () {
    document.getElementById("app").innerHTML = `<h3>File List:</h3><br>
    <h3>Upload:</h3>
    <ul id="file-list"></ul>
    <form action="/upload" method="POST" enctype="multipart/form-data" id="upload">
    <label for="file-upload">Select a file:</label>
    <input type="file" name="uploaded_file" />
    <button type="submit">Upload</button>&nbsp;
    <input type="checkbox" name="overwrite" value="true">
    <label for="overwrite">Overwrite</label></form><br>
    <a href="/signout" id="signout">Sign Out</a>`;

    document.getElementById("signout").addEventListener('click', async (e) => {
        e.preventDefault();
        url = e.target.href;
        try {
            const response = await fetch(url, { method: 'GET' });
            if (!response.ok) {
                alert('Failed response');
            }
        } catch (error) {
            console.error('Request failed:', error);
        }
        navigateTo('/');
    });

    document.getElementById("upload").addEventListener('submit', async (e) => {
        e.preventDefault();
        const form = e.target;
        const formData = new FormData(form);;
        try {

            const response = await fetch(form.action, {
                method: form.method,
                body: formData,
            });

            if (!response.ok) throw new Error("Submission failed");

            navigateTo('/files');
        } catch (error) {
            console.error(error);
            alert("There was an error submitting the form.");
        }
    });

    const listContainer = document.getElementById('file-list');
    try {
        const response = await fetch('/files');
        if (!response.ok) throw new Error(`HTTP error! Status: ${response.status}`);

        const items = await response.json();

        items.forEach((item, index) => {
            async function handler(e) {
                e.preventDefault();
                url = e.target.href;
                try {
                    const response = await fetch(url, { method: 'GET' });
                    if (!response.ok) {
                        alert('Failed response');
                    }
                } catch (error) {
                    console.error('Request failed:', error);
                }
                navigateTo('/files');
            }

            const li = document.createElement('li');

            const a = document.createElement("a");
            a.href = `/download?f=${item}`;
            a.textContent = `${item}`;
            a.style.marginRight = '16px';
            //a.addEventListener('click', handler);

            li.appendChild(a);

            const b = document.createElement("a");
            b.href = `/delete?f=${item}`;
            b.textContent = `delete`;
            b.addEventListener('click', handler);

            li.appendChild(b);

            listContainer.appendChild(li);
        });
    } catch (error) {
        listContainer.textContent = 'Failed to load items.';
        console.error('Error fetching JSON:', error);
    }
}

function NotFound () {
    document.getElementById("app").innerHTML = `<h1>404</h1><p>Page not found.</p>`;
}

const routes = {
    "/" : Home,
    "/sign_in": SignIn,
    "/sign_up": SignUp,
    "/files": Files
};

function router() {
    const path = window.location.pathname;
    const callbacks = routes[path] || NotFound;
    callbacks(path);
}

function navigateTo(url) {
    window.history.pushState(null, null, url);
    router();
}

document.addEventListener("click", (e) => {
    const link = e.target.closest("[data-link]");
    if (link) {
        e.preventDefault();
        navigateTo(link.getAttribute("href"));
    }
});

window.addEventListener("popstate", router);
document.addEventListener("DOMContentLoaded", router);




