# StationMeteo

Projet bloc système embarqué A2 2023

## etatCapteur

### Description
Permet de vérifier que les capteurs communiquent bien avec l'Arduino. Pour cela, nous nous servons de l'instruction Wire qui va permettre de tester la connexion.

Ensuite, dans la boucle POUR, le programme teste 2 fois la connexion pour chaque capteurs.

L'instruction Wire.endTransmission permet de mettre fin à la connexion. Si la connexion a échoué, cette instruction retourne False, sinon True.

L'autre instruction Wire.getWireTimeoutFlag() vérifie si un délai d’attente s’est produit et permet aussi de détecter une permet de connexion.

Si le nombre de test de connexion perdues est égal à 2, alors le capteur est considéré comme défectueux.

### Syntaxe