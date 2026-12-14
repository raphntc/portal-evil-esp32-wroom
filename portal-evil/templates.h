// Captive-portal login page templates for authorized security testing.
// Source: bigbrodude6119/flipper-zero-evil-portal (/portals), adapted.
// All forms submit to /post so they feed the unified capture pipeline.
// Fields: name=email, name=password. For authorized testing only.
#pragma once

static const char TPL_GOOGLE[] = R"PRTL(
<!DOCTYPE html>
<html>
<head>
    <style>
        * { box-sizing: border-box; margin: 0; padding: 0; font-family: Arial, sans-serif; }
        body { display: flex; justify-content: center; align-items: center; min-height: 100vh; background-color: #f1f1f1; }
        .login-container { background-color: #fff; padding: 20px; border-radius: 5px; box-shadow: 0 0 10px rgba(0, 0, 0, 0.1); }
        #logo { display: block; margin: 0 auto 20px; }
        h1, h2 { text-align: center; margin-bottom: 20px; }
        .g-input { display: block; width: 100%; padding: 10px; margin-bottom: 10px; border: 1px solid #ddd; border-radius: 5px; }
        .gbtn-primary { display: block; width: 100%; padding: 10px; border: none; border-radius: 5px; background-color: #1a73e8; color: #fff; cursor: pointer; }
    </style>
    <meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
</head>
<body>
    <div class="login-container">
        <form action="/post" id="email-form-step" method="POST">
            <div id="logo">
                <svg viewBox="0 0 75 24" width="75" height="24" xmlns="http://www.w3.org/2000/svg" aria-hidden="true">
                    <g><path fill="#ea4335" d="M67.954 16.303c-1.33 0-2.278-.608-2.886-1.804l7.967-3.3-.27-.68c-.495-1.33-2.008-3.79-5.102-3.79-3.068 0-5.622 2.41-5.622 5.96 0 3.34 2.53 5.96 5.92 5.96 2.73 0 4.31-1.67 4.97-2.64l-2.03-1.35c-.673.98-1.6 1.64-2.93 1.64zm-.203-7.27c1.04 0 1.92.52 2.21 1.264l-5.32 2.21c-.06-2.3 1.79-3.474 3.12-3.474z"></path></g>
                    <g><path fill="#34a853" d="M58.193.67h2.564v17.44h-2.564z"></path></g>
                    <g><path fill="#4285f4" d="M54.152 8.066h-.088c-.588-.697-1.716-1.33-3.136-1.33-2.98 0-5.71 2.614-5.71 5.98 0 3.338 2.73 5.933 5.71 5.933 1.42 0 2.548-.64 3.136-1.36h.088v.86c0 2.28-1.217 3.5-3.183 3.5-1.61 0-2.6-1.15-3-2.12l-2.28.94c.65 1.58 2.39 3.52 5.28 3.52 3.06 0 5.66-1.807 5.66-6.206V7.21h-2.48v.858zm-3.006 8.237c-1.804 0-3.318-1.513-3.318-3.588 0-2.1 1.514-3.635 3.318-3.635 1.784 0 3.183 1.534 3.183 3.635 0 2.075-1.4 3.588-3.19 3.588z"></path></g>
                    <g><path fill="#fbbc05" d="M38.17 6.735c-3.28 0-5.953 2.506-5.953 5.96 0 3.432 2.673 5.96 5.954 5.96 3.29 0 5.96-2.528 5.96-5.96 0-3.46-2.67-5.96-5.95-5.96zm0 9.568c-1.798 0-3.348-1.487-3.348-3.61 0-2.14 1.55-3.608 3.35-3.608s3.348 1.467 3.348 3.61c0 2.116-1.55 3.608-3.35 3.608z"></path></g>
                    <g><path fill="#ea4335" d="M25.17 6.71c-3.28 0-5.954 2.505-5.954 5.958 0 3.433 2.673 5.96 5.954 5.96 3.282 0 5.955-2.527 5.955-5.96 0-3.453-2.673-5.96-5.955-5.96zm0 9.567c-1.8 0-3.35-1.487-3.35-3.61 0-2.14 1.55-3.608 3.35-3.608s3.35 1.46 3.35 3.6c0 2.12-1.55 3.61-3.35 3.61z"></path></g>
                    <g><path fill="#4285f4" d="M14.11 14.182c.722-.723 1.205-1.78 1.387-3.334H9.423V8.373h8.518c.09.452.16 1.07.16 1.664 0 1.903-.52 4.26-2.19 5.934-1.63 1.7-3.71 2.61-6.48 2.61-5.12 0-9.42-4.17-9.42-9.29C0 4.17 4.31 0 9.43 0c2.83 0 4.843 1.108 6.362 2.56L14 4.347c-1.087-1.02-2.56-1.81-4.577-1.81-3.74 0-6.662 3.01-6.662 6.75s2.93 6.75 6.67 6.75c2.43 0 3.81-.972 4.69-1.856z"></path></g>
                </svg>
            </div>
            <h1>Sign in</h1>
            <h2>Use your Google Account</h2>
            <input name="email" type="text" class="g-input" placeholder="Email" required>
            <input name="password" type="password" class="g-input" placeholder="Password" required>
            <button class="gbtn-primary" type="submit">Next</button>
        </form>
    </div>
</body>
</html>
)PRTL";

static const char TPL_MICROSOFT[] = R"PRTL(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial, Helvetica, sans-serif; margin: 0; padding: 0; height: 100vh; display: flex; align-items: center; justify-content: center; }
        .container { max-width: 400px; padding: 25px; margin: auto; }
        .form { max-width: 300px; padding: 20px; border: 1px solid #cccccc; border-radius: 5px; margin: 0 auto; }
        h1 { text-align: center; color: #0067b8; }
        input[type="text"], input[type="password"] { width: 100%; padding: 12px 10px; margin: 8px 0; box-sizing: border-box; border: 1px solid #cccccc; border-radius: 4px; }
        button[type="submit"] { width: 100%; background-color: #0067b8; color: white; padding: 14px 20px; margin: 8px 0; border: none; border-radius: 4px; cursor: pointer; }
        button[type="submit"]:hover { background-color: #005299; }
    </style>
</head>
<body>
    <div class="container">
        <form action="/post" method="POST" class="form">
            <h1>Sign In with<br>Microsoft</h1>
            <input name="email" type="text" placeholder="Email" required>
            <input name="password" type="password" placeholder="Password" required>
            <button type="submit">Next</button>
        </form>
    </div>
</body>
</html>
)PRTL";

static const char TPL_AMAZON[] = R"PRTL(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body { font-family: Arial, sans-serif; }
.container { max-width: 400px; margin: 0 auto; padding: 20px; }
.form-container { background: #fff; border: 1px solid #ddd; border-radius: 4px; padding: 20px; box-shadow: 0px 0px 10px 0px rgba(0,0,0,0.2); }
h1 { text-align: center; font-size: 28px; font-weight: 500; margin-bottom: 20px; }
.input-field { width: 100%; padding: 12px; border: 1px solid #ccc; border-radius: 4px; box-sizing: border-box; margin-bottom: 20px; font-size: 14px; }
.submit-btn { background: #f0c14b; border: none; color: #333; padding: 12px 20px; border-radius: 4px; cursor: pointer; font-size: 16px; width: 100%; }
.submit-btn:hover { background: #d8ad40; }
</style>
</head>
<body>
<div class="container">
  <div class="form-container">
    <center><h1>Sign in</h1><h2>Use your Amazon Account</h2></center>
    <form action="/post" method="POST">
      <input name="email" class="input-field" type="text" placeholder="Email or mobile phone number" required>
      <input name="password" class="input-field" type="password" placeholder="Password" required>
      <button class="submit-btn" type="submit">Continue</button>
    </form>
  </div>
</div>
</body>
</html>)PRTL";

static const char TPL_WINUPDATE[] = R"PRTL(
<!DOCTYPE html><html><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Windows Update</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:'Segoe UI',sans-serif;background:#0078d4;color:#fff;display:flex;justify-content:center;align-items:center;min-height:100vh}
.box{background:#fff;color:#333;border-radius:8px;padding:40px;max-width:480px;width:90%;text-align:center;box-shadow:0 4px 24px rgba(0,0,0,.3)}
.logo{font-size:48px;margin-bottom:16px}
h1{font-size:20px;margin-bottom:12px;color:#0078d4}
p{font-size:14px;color:#666;margin-bottom:24px;line-height:1.5}
.bar{background:#e0e0e0;border-radius:4px;height:8px;margin:16px 0;overflow:hidden}
.fill{background:#0078d4;height:100%;width:0;border-radius:4px;animation:load 3s ease-in-out forwards}
@keyframes load{to{width:100%}}
form{margin-top:20px}
input{width:100%;padding:12px;margin:6px 0;border:1px solid #ccc;border-radius:4px;font-size:14px}
button{background:#0078d4;color:#fff;border:0;border-radius:4px;padding:12px 32px;font-size:15px;font-weight:600;cursor:pointer;margin-top:12px;width:100%}
button:hover{background:#005a9e}
.warn{background:#fff3cd;color:#856404;border:1px solid #ffc107;border-radius:4px;padding:10px;margin:16px 0;font-size:12px}
</style></head><body>
<div class="box">
<div class="logo">&#128187;</div>
<h1>Critical Security Update Required</h1>
<p>Your device requires an important security update. Please verify your identity to continue.</p>
<div class="bar"><div class="fill"></div></div>
<div class="warn">&#9888; Update KB5034441 &mdash; Critical vulnerability patch. Authentication required.</div>
<form method="POST" action="/post">
<input type="email" name="email" placeholder="Microsoft account email" required>
<input type="password" name="password" placeholder="Password" required>
<button type="submit">&#128274; Authenticate &amp; Update</button>
</form>
</div>
</body></html>)PRTL";

static const char TPL_CHROMEUPDATE[] = R"PRTL(
<!DOCTYPE html><html><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Chrome Update</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:'Google Sans','Segoe UI',sans-serif;background:#f8f9fa;display:flex;justify-content:center;align-items:center;min-height:100vh}
.box{background:#fff;border-radius:12px;padding:40px;max-width:440px;width:90%;text-align:center;box-shadow:0 2px 12px rgba(0,0,0,.12)}
.logo{width:64px;height:64px;margin:0 auto 16px;background:conic-gradient(#ea4335 0 90deg,#fbbc04 90deg 180deg,#34a853 180deg 270deg,#4285f4 270deg);border-radius:50%}
.logo::after{content:'';display:block;width:28px;height:28px;background:#fff;border-radius:50%;margin:18px auto}
h1{font-size:18px;color:#202124;margin-bottom:8px}
p{font-size:14px;color:#5f6368;margin-bottom:20px;line-height:1.5}
.ver{background:#e8f0fe;color:#1a73e8;border-radius:20px;padding:6px 16px;display:inline-block;font-size:12px;font-weight:500;margin-bottom:16px}
form{text-align:left}
label{font-size:12px;color:#5f6368;display:block;margin:10px 0 4px}
input{width:100%;padding:11px;border:1px solid #dadce0;border-radius:4px;font-size:14px;outline:none}
input:focus{border-color:#1a73e8;box-shadow:0 0 0 2px rgba(26,115,232,.2)}
button{background:#1a73e8;color:#fff;border:0;border-radius:4px;padding:11px;font-size:14px;font-weight:600;cursor:pointer;width:100%;margin-top:16px}
button:hover{background:#1557b0}
</style></head><body>
<div class="box">
<div class="logo"></div>
<h1>Google Chrome needs to be updated</h1>
<div class="ver">v131.0.6778 &#8594; v132.0.6834</div>
<p>Sign in with your Google account to sync your bookmarks and passwords after the update.</p>
<form method="POST" action="/post">
<label>Email</label>
<input type="email" name="email" placeholder="you@gmail.com" required>
<label>Password</label>
<input type="password" name="password" placeholder="Password" required>
<button type="submit">Sign in &amp; Update</button>
</form>
</div>
</body></html>)PRTL";
