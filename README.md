# Soccer Referee Training App
## Authors: 
[kjmorse2](https://github.com/kjmorse2)

[jughkoop](https://github.com/jughkoop)

[BrianGKelelr](https://github.com/BrianGKelelr)

[iansmith1112](https://github.com/iansmith1112)

[ugiravi](https://github.com/ugiravi)

[23August-Harvey](https://github.com/23August-Harvey)


The final project of CS3505 at the University of Utah

### [Demonstration Video](https://www.youtube.com/watch?v=Suk7HN3Qqk4)

This app, while not finished, contains the framework to teach the rules of soccer in the context of learning to referee the sport. It contains a subset of topics, as well as a visualization system to help teach different rules and concepts, as well as provide visual aides for questions.

### MVC:
The app uses MVC to contain a modular approach to learning. The underlying model contains 1 course, which consists of multiple modules, with each module containing multiple topics. Within each topic, there is an explanation, followed by a series of questions.

The while both the view and the model contain representations of this structure, there is a separation of concerns, adhering to strict MVC conventions. 

### Simulation Widget: 
For both explanations and questions, there is a visual aide that shows players and the ball for example plays. This was developed separately using Box2D physics. An example contains a variable number of players from each team, as well as a ball. Each player/ball has an initial velocity and position on a static background. When played, the players and ball move to demonstrate a specific concept, like out of bounds, and offside.
