importScripts("https://www.gstatic.com/firebasejs/10.7.0/firebase-app-compat.js");
importScripts("https://www.gstatic.com/firebasejs/10.7.0/firebase-messaging-compat.js");

firebase.initializeApp({
  apiKey: "AIzaSyCDUDkhYwWfrig_XhKIZcPgIKDPTpGM3k0",
  authDomain: "colleg-alert-app.firebaseapp.com",
  projectId: "colleg-alert-app",
  storageBucket: "colleg-alert-app.firebasestorage.app",
  messagingSenderId: "92765639097",
  appId: "1:92765639097:web:2545c86a5f0f55d988a668"
});

const messaging = firebase.messaging();