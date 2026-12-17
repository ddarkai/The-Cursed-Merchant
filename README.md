Cursed Merchant

An interactive tool for analysing probability and risk.
Players engage with a merchant who provides progressively more risky
card selection options. Both the prize for successful selections and

risk of losing gold grows over successive game rounds.

This project implements mathematical analysis, along with

containerisation, orchestration, automated testing and CI.
## Features
5 rounds – escalating level of challenge and prizes.
Randomly selected ‘golden’ and ‘cursed’ cards.
One-off ‘spell’ which can protect 80% of players’ gold.
Analysis of expected gold values to assist players’ choices.
Personalised probability analysis tool.
Animated web interface with audio.
Game play
Players begin with 50 units of gold. They can buy a spell (for 15
gold) which can be used just once.
RoundWinning %Curse %Prize
———————– ———————– —————–
The Gift 100% 0% 10
The Temptation 85% 15% 30
The Bargain 65% 35% 80
The Greed 40% 60% 250
The Final Curse 15% 85% 1500
Players can choose to either select cards, buy the spell or exit.
Maths Analysis
Three choices are analysed by the maths analysis tool to determine
which option provides players with the greatest expected amount of
gold for each round.
Winning probability = number of gold cards / total number of cards
Normal card selection = winning probability x (current gold + prize)
Gold left after spell purchase = current gold – spell cost
Protected card selection = winning probability x (gold left + prize)
+ losing probability x gold left x spell protection (%)/100
The best choice (highest expected gold) is suggested to players.
Technologies
TechnologyFunction
———————– ————————————————————————

C Maths analysis and game functionality
HTML, CSS, JS Web interface

Python Interface between web site and Docker
Docker Application containerisation – allows applications to be run
consistently across different machines
Kubernetes Manages and schedules containers
Bash Automate testing of apps
Git/GitHub Store and manage code
GitHub Actions Continuously analyses code changes – performs automatic
checks for issues
## Installation
Ubuntu (via WSL 2) was used to develop this project.
Software required includes: GCC, Git, Bash, Python 3, curl,
Docker, Kubernetes and kubectl.
```bash

git clone https://github.com/ddarkai/The-Cursed-Merchant.git
cd The-Cursed-Merchant
```
Running the C software
Choose between Calculator and Merchant modes.
Note – the maths analysis tool can also take six command line
parameters (in this order).
```bash
gcc -std=c17 -Wall -Wextra merchant.c -o merchant
./merchant
```
For example:
```text
Gold cards | Cursed cards | Current gold | Reward | Protection | Charm price
```
Expected outputs:
```bash
./merchant 7 3 50 20 40 5
```
Docker
A docker container provides a self-contained environment in which
applications can be run. Docker creates an ‘image’ comprising both
an application and any supporting software required to run it –
ensuring that applications can be reliably run on suitable machines.
A multi-stage build approach is used in the Dockerfile. Firstly, the
C application is compiled and tested. Secondly, the compiled C
application is placed in a reduced size Debian container along with
a non-privileged user account.
To create a Docker image:
```text
Winning chance: 70.00%
Losing chance: 30.00%
Expected gold:
Walk away: 50.00
Draw normally: 49.00
Draw with charm: 50.90
Advice: Use your magical charm!
```
To run the maths analysis tool:
```bash
docker build -t cursed-merchant:1.0 .
```
To run the game:
```bash
docker run --rm cursed-merchant:1.0 7 3 50 20 40 5
```
Kubernetes
Kubernetes manages, and automatically schedules, containers to run
applications.
Within Kubernetes, the smallest unit for deployment is known as a
Pod. For this project, each Pod hosts one merchant container.
Docker Desktop Kubernetes (with kubeadm) was used along with our
self-built Docker image (cursed-merchant:1.0) to run the project.
FileFunction
———————– ————————————————
Job.yaml Run one maths analysis task
ParallelJob.yaml Run three maths analysis tasks simultaneously
CronJob.yaml Run maths analysis tasks every 5 minutes
Check your Kubernetes cluster and then deploy:
```bash
docker run --rm -it --entrypoint ./merchant cursed-merchant:1.0
```
Examine output data:
```bash
kubectl get nodes
kubectl apply -f Job.yaml
kubectl apply -f ParallelJob.yaml
kubectl apply -f CronJob.yaml
```
To manually initiate the periodic maths analysis task:
```bash
kubectl get jobs
kubectl get pods
kubectl get cronjobs
kubectl logs job/merchant-job
kubectl logs -l job-name=merchant-parallel --prefix=true
```
When you have finished with the project, delete the deployed items:
```bash
kubectl create job merchant-manual --from=cronjob/merchant-cronjob
kubectl logs job/merchant-manual
```
Web site
The web site interacts with a Python back-end which runs the Dockerised
C application. Results are passed back to the web site in JSON format.
Build and start the web site server:
```bash
kubectl delete cronjob merchant-cronjob
kubectl delete job merchant-job merchant-parallel merchant-manual --ignore-not-found
```
Then open http://127.0.0.1:8080 in a web browser.
Both Calculator and Merchant modes are available via the web site.
Audio can also be turned on via the audio option.
Automated Tests
Automated tests are used to check:
Mathematical calculations
Valid input
Correct operation of containers
Interactions between different elements within the system.
TestCoverage
———————– —————————————
C unit testsEight maths-based tests
test.shTen command line and input validation tests
test-web.shCheck web site is operational and analyse web API
responses
Docker testsAutomated tests whilst building Docker images
Execute automated C and Bash tests:
```bash
docker build -t cursed-merchant:web .
python3 server.py
```
Execute container automated tests:
```bash
bash test.sh
./merchant --test
```
Whilst the server is running, in another terminal window execute
automated web site tests:
```bash
docker run --rm cursed-merchant:1.0 --test
```
```bash
bash test-web.sh
```
GitHub Actions
Continuous Integration automatically analyses code changes to detect
any new issues.
On pushing code and initiating pull requests two separate processes
are run:
ci.yml – builds the C application, runs automated tests and builds
the Docker image. It also checks outputs from the maths analysis
tool.
ci-website.yml – checks web site files and ensures correct Python
and JavaScript syntax. It then builds the Docker image and runs
tests on the web server.
Both of these processes can also be initiated manually.
See GitHub Actions here:
https://github.com/ddarkai/The-Cursed-Merchant/actions

## Credits

Produced by Dion Steffens for Software Development and Operation.

During development AI was used to help generate code, identify and
explain issues and design both the web site and graphics.

‘Defeat’ audio –
[@soundeffectsonabudget](https://www.tiktok.com/@soundeffectsonabudget/video/7640064283593690382)

![screenshot of actual Cursed Merchant website](image.png)