import 'firebase_options.dart';
import 'package:flutter/material.dart';
import 'package:firebase_core/firebase_core.dart';
import 'package:cloud_firestore/cloud_firestore.dart';
import 'package:firebase_messaging/firebase_messaging.dart';
import 'package:intl/intl.dart';

void main() async {
  WidgetsFlutterBinding.ensureInitialized();

  await Firebase.initializeApp(
    options: DefaultFirebaseOptions.currentPlatform,
  );

  runApp(const CollegeAlertApp());
}

class CollegeAlertApp extends StatelessWidget {
  const CollegeAlertApp({super.key});

  @override
  Widget build(BuildContext context) {
    return const MaterialApp(
      debugShowCheckedModeBanner: false,
      home: HomeScreen(),
    );
  }
}

class HomeScreen extends StatefulWidget {
  const HomeScreen({super.key});

  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> {

  @override
  void initState() {
    super.initState();

    requestNotificationPermission();

    // 🔥 AUTO TOKEN HANDLING (IMPORTANT FIX)
    getToken();
    saveTokenToFirestore();

    FirebaseMessaging.onMessage.listen((RemoteMessage message) {
      if (message.notification != null && mounted) {
        showDialog(
          context: context,
          builder: (_) => AlertDialog(
            title: Text(message.notification!.title ?? "No Title"),
            content: Text(message.notification!.body ?? "No Body"),
            actions: [
              TextButton(
                onPressed: () => Navigator.pop(context),
                child: const Text("OK"),
              )
            ],
          ),
        );
      }
    });
  }

  //  Notification permission
  void requestNotificationPermission() async {
    await FirebaseMessaging.instance.requestPermission();
  }

  // 📲 Get token (debug)
  void getToken() async {
    String? token = await FirebaseMessaging.instance.getToken();
    print("FCM Token: $token");
  }

  // 💾 Save token to Firestore (FIXED VERSION)
  void saveTokenToFirestore() async {
    String? token = await FirebaseMessaging.instance.getToken();

    if (token != null) {
      await FirebaseFirestore.instance
          .collection('device_tokens')
          .doc('student1')
          .set({
        'token': token,
      });

      print("Token saved to Firestore");
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: const Text('📢 College Alerts'),
        centerTitle: true,
      ),

      body: StreamBuilder<QuerySnapshot>(
        stream: FirebaseFirestore.instance
            .collection('events')
            .orderBy('date', descending: true)
            .snapshots(),
        builder: (context, snapshot) {

          if (!snapshot.hasData) {
            return const Center(child: CircularProgressIndicator());
          }

          final docs = snapshot.data!.docs;

          return ListView.builder(
            itemCount: docs.length,
            itemBuilder: (context, index) {
              final event = docs[index];
              final docId = event.id;

              String dateText = '';

              try {
                final value = event['date'];
                if (value is Timestamp) {
                  dateText = DateFormat('dd MMM yyyy').format(value.toDate());
                }
              } catch (_) {
                dateText = 'No Date';
              }

              return Card(
                margin: const EdgeInsets.all(10),
                child: ListTile(
                  leading: const Icon(Icons.event),
                  title: Text(event['title']),
                  subtitle: Text('$dateText - ${event['venue']}'),
                  trailing: IconButton(
                    icon: const Icon(Icons.delete, color: Colors.red),
                    onPressed: () async {
                      await FirebaseFirestore.instance
                          .collection('events')
                          .doc(docId)
                          .delete();
                    },
                  ),
                ),
              );
            },
          );
        },
      ),

      floatingActionButton: FloatingActionButton(
        child: const Icon(Icons.add),
        onPressed: () {
          Navigator.push(
            context,
            MaterialPageRoute(
              builder: (context) => const AddEventScreen(),
            ),
          );
        },
      ),
    );
  }
}

class AddEventScreen extends StatefulWidget {
  const AddEventScreen({super.key});

  @override
  State<AddEventScreen> createState() => _AddEventScreenState();
}

class _AddEventScreenState extends State<AddEventScreen> {

  final titleController = TextEditingController();
  final venueController = TextEditingController();
  DateTime? selectedDate;

  Future<void> saveEvent() async {
    if (titleController.text.isEmpty ||
        venueController.text.isEmpty ||
        selectedDate == null) {
      return;
    }

    await FirebaseFirestore.instance.collection('events').add({
      'title': titleController.text,
      'venue': venueController.text,
      'date': Timestamp.fromDate(selectedDate!),
    });

    Navigator.pop(context);
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text("Add Event")),
      body: Padding(
        padding: const EdgeInsets.all(16),
        child: Column(
          children: [
            TextField(
              controller: titleController,
              decoration: const InputDecoration(labelText: "Event Title"),
            ),
            TextField(
              controller: venueController,
              decoration: const InputDecoration(labelText: "Venue"),
            ),
            const SizedBox(height: 20),

            ElevatedButton(
              onPressed: () async {
                DateTime? picked = await showDatePicker(
                  context: context,
                  initialDate: DateTime.now(),
                  firstDate: DateTime(2020),
                  lastDate: DateTime(2035),
                );

                if (picked != null) {
                  setState(() {
                    selectedDate = picked;
                  });
                }
              },
              child: const Text("Pick Date"),
            ),

            const SizedBox(height: 20),

            ElevatedButton(
              onPressed: saveEvent,
              child: const Text("Save Event"),
            ),
          ],
        ),
      ),
    );
  }
}